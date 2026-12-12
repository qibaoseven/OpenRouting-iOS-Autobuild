#include "debug/debugMemoryLeak.h"

#include "board/BasicBoard.h"
#include "board/BoardOutline.h"
#include "board/Component.h"
#include "board/ComponentOutline.h"
#include "board/DrillItem.h"
#include "board/ObstacleArea.h"
#include "board/Components.h"
#include "board/Item.h"
#include "board/ItemSearchTreesInfo.h"
#include "board/Pin.h"
#include "board/PolylineTrace.h"
#include "board/Via.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "datastructures/ShapeTree.h"
#include "datastructures/UndoableObjects.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/PolygonShape.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/PolylineArea.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Vector.h"
#include "library/BoardLibrary.h"
#include "library/Package.h"
#include "library/Packages.h"
#include "library/Padstack.h"
#include "library/Padstacks.h"

#include <cstdio>
#include <cstdlib>
#ifndef WINDOWS
#include <execinfo.h>
#endif
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {
// the backtrace per object costs more than the routing, so it only runs on request
bool enabled()
{
    static const bool on = std::getenv("FR_DEBUG_LEAKS") != nullptr;
    return on;
}

std::unordered_set<debugMemoryLeak*>& live_set()
{
    static auto* set = new std::unordered_set<debugMemoryLeak*>;
    return *set;
}

struct Walk {
    debugMemoryLeak* source = nullptr;
    std::unordered_set<debugMemoryLeak*>* marked = nullptr;
    std::vector<debugMemoryLeak*>* queue = nullptr;
    std::unordered_map<debugMemoryLeak*, int>* incoming = nullptr;
    std::unordered_map<debugMemoryLeak*, debugMemoryLeak*>* parent = nullptr;
};

std::vector<debugMemoryLeak*>& keep_list()
{
    static auto* list = new std::vector<debugMemoryLeak*>;
    return *list;
}

std::vector<debugMemoryLeak*>& hold_list()
{
    static auto* list = new std::vector<debugMemoryLeak*>;
    return *list;
}

void seed(debugMemoryLeak* obj, Walk& walk)
{
    if (obj == nullptr || walk.marked == nullptr)
        return;
    if (walk.marked->insert(obj).second) {
        walk.queue->push_back(obj);
        if (walk.parent != nullptr && walk.source != nullptr)
            (*walk.parent)[obj] = walk.source;
    }
}

void seed_polygon_shape(geometry::planar::Shape* shape, Walk& walk)
{
    auto* poly = dynamic_cast<geometry::planar::PolygonShape*>(shape);
    if (poly == nullptr)
        return;
    for (int32_t i = 0; i < poly->corners.length; ++i)
        seed(dynamic_cast<debugMemoryLeak*>(poly->corners[i]), walk);
    seed(dynamic_cast<debugMemoryLeak*>(poly->precalculated_bounding_box), walk);
    seed(dynamic_cast<debugMemoryLeak*>(poly->precalculated_bounding_octagon), walk);
    for (int32_t i = 0; i < poly->precalculated_convex_pieces.length; ++i)
        seed(dynamic_cast<debugMemoryLeak*>(poly->precalculated_convex_pieces[i]), walk);
}

void seed_area(geometry::planar::Area* area, Walk& walk)
{
    if (area == nullptr)
        return;
    seed(dynamic_cast<debugMemoryLeak*>(area), walk);
    seed(dynamic_cast<debugMemoryLeak*>(area->get_border()), walk);
    seed_polygon_shape(area->get_border(), walk);
    java::Array<geometry::planar::Shape*> holes = area->get_holes();
    for (int32_t i = 0; i < holes.length; ++i) {
        seed(dynamic_cast<debugMemoryLeak*>(holes[i]), walk);
        seed_polygon_shape(holes[i], walk);
    }
    if (auto* poly_area = dynamic_cast<geometry::planar::PolylineArea*>(area)) {
        for (int32_t i = 0; i < poly_area->precalculated_convex_pieces.length; ++i)
            seed(dynamic_cast<debugMemoryLeak*>(poly_area->precalculated_convex_pieces[i]), walk);
    }
}

void seed_shape(geometry::planar::TileShape* shape, Walk& walk)
{
    seed(dynamic_cast<debugMemoryLeak*>(shape), walk);
}

void seed_info(board::ItemSearchTreesInfo* info, Walk& walk)
{
    if (info == nullptr || info->tree_list == nullptr)
        return;
    for (auto* tree_info : java::iterate(info->tree_list)) {
        java::Array<geometry::planar::TileShape*> shapes = tree_info->precalculated_tree_shapes;
        for (int32_t i = 0; i < shapes.length; ++i)
            seed_shape(shapes[i], walk);
    }
}

void seed_tree(datastructures::ShapeTree_TreeNode* node, Walk& walk)
{
    if (node == nullptr)
        return;
    seed_shape(dynamic_cast<geometry::planar::TileShape*>(node->bounding_shape), walk);
    if (auto* leaf = dynamic_cast<datastructures::ShapeTree_Leaf*>(node)) {
        if (auto* trace = dynamic_cast<board::PolylineTrace*>(leaf->object))
            seed(trace->lines, walk);
        if (auto* item = dynamic_cast<board::Item*>(leaf->object))
            seed_info(item->search_trees_info, walk);
    }
    if (auto* inner = dynamic_cast<datastructures::ShapeTree_InnerNode*>(node)) {
        seed_tree(inner->first_child, walk);
        seed_tree(inner->second_child, walk);
    }
}

void seed_board(board::BasicBoard* board, Walk& walk)
{
    seed_shape(board->bounding_box, walk);
    seed_shape(board->update_box, walk);
    if (board->components != nullptr && board->components->component_arr != nullptr) {
        for (auto* comp : java::iterate(board->components->component_arr)) {
            if (comp != nullptr)
                seed(dynamic_cast<debugMemoryLeak*>(comp->location), walk);
        }
    }
    if (board->library != nullptr && board->library->padstacks != nullptr && board->library->padstacks->padstack_arr != nullptr) {
        java::util::Vector<library::Padstack*>* pads = board->library->padstacks->padstack_arr;
        for (int32_t i = 0; i < pads->size(); ++i) {
            library::Padstack* pad = pads->elementAt(i);
            if (pad == nullptr)
                continue;
            for (int32_t s = 0; s < pad->shapes.length; ++s)
                seed(dynamic_cast<debugMemoryLeak*>(pad->shapes[s]), walk);
        }
    }
    if (board->library != nullptr && board->library->via_padstacks != nullptr) {
        for (auto* pad : java::iterate(board->library->via_padstacks)) {
            if (pad == nullptr)
                continue;
            for (int32_t s = 0; s < pad->shapes.length; ++s)
                seed(dynamic_cast<debugMemoryLeak*>(pad->shapes[s]), walk);
        }
    }
    if (board->library != nullptr && board->library->packages != nullptr && board->library->packages->package_arr != nullptr) {
        for (auto* package : java::iterate(board->library->packages->package_arr)) {
            if (package == nullptr)
                continue;
            for (int32_t i = 0; i < package->outline.length; ++i)
                seed(dynamic_cast<debugMemoryLeak*>(package->outline[i]), walk);
            for (int32_t i = 0; i < package->keepout_arr.length; ++i) {
                if (package->keepout_arr[i] != nullptr)
                    seed(dynamic_cast<debugMemoryLeak*>(package->keepout_arr[i]->area), walk);
            }
        }
    }
    if (board->get_items() != nullptr) {
        for (auto* item : java::iterate(board->get_items())) {
            if (item == nullptr)
                continue;
            seed_info(item->search_trees_info, walk);
            if (auto* trace = dynamic_cast<board::PolylineTrace*>(item))
                seed(trace->lines, walk);
        }
    }
    if (board->item_list != nullptr && board->item_list->objects != nullptr) {
        for (auto& entry : board->item_list->objects->data) {
            for (auto* node = entry.second; node != nullptr; node = node->undo_object) {
                auto* item = dynamic_cast<board::Item*>(node->object);
                if (item == nullptr)
                    continue;
                seed(dynamic_cast<debugMemoryLeak*>(item), walk);
                seed_info(item->search_trees_info, walk);
                if (auto* trace = dynamic_cast<board::PolylineTrace*>(item))
                    seed(trace->lines, walk);
                java::Array<geometry::planar::Shape*>* pad_shapes = nullptr;
                if (auto* pin = dynamic_cast<board::Pin*>(item))
                    pad_shapes = &pin->precalculated_shapes;
                else if (auto* via = dynamic_cast<board::Via*>(item))
                    pad_shapes = &via->precalculated_shapes;
                if (pad_shapes != nullptr) {
                    for (int32_t i = 0; i < pad_shapes->length; ++i)
                        seed(dynamic_cast<debugMemoryLeak*>((*pad_shapes)[i]), walk);
                }
                if (auto* drill = dynamic_cast<board::DrillItem*>(item))
                    seed(dynamic_cast<debugMemoryLeak*>(drill->center), walk);
                if (auto* outline = dynamic_cast<board::BoardOutline*>(item)) {
                    for (int32_t i = 0; i < outline->shapes.length; ++i) {
                        seed(dynamic_cast<debugMemoryLeak*>(outline->shapes[i]), walk);
                        seed_polygon_shape(outline->shapes[i], walk);
                    }
                    for (int32_t i = 0; i < outline->keepout_lines.length; ++i)
                        seed(dynamic_cast<debugMemoryLeak*>(outline->keepout_lines[i]), walk);
                    seed_area(outline->keepout_area, walk);
                }
                if (auto* obstacle = dynamic_cast<board::ObstacleArea*>(item)) {
                    seed_area(obstacle->relative_area, walk);
                    seed_area(obstacle->precalculated_absolute_area, walk);
                }
                if (auto* comp_outline = dynamic_cast<board::ComponentOutline*>(item)) {
                    seed_area(comp_outline->relative_area, walk);
                    seed_area(comp_outline->precalculated_absolute_area, walk);
                }
            }
        }
    }
    if (board->item_list != nullptr && board->item_list->deleted_objects_stack != nullptr) {
        java::util::Vector<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>* stack =
            board->item_list->deleted_objects_stack;
        for (int32_t i = 0; i < stack->size(); ++i) {
            java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>* list = stack->elementAt(i);
            if (list == nullptr)
                continue;
            for (auto* node : java::iterate(list)) {
                if (node == nullptr)
                    continue;
                for (auto* n = node; n != nullptr; n = n->undo_object) {
                    auto* item = dynamic_cast<board::Item*>(n->object);
                    if (item == nullptr)
                        continue;
                    seed_info(item->search_trees_info, walk);
                    if (auto* trace = dynamic_cast<board::PolylineTrace*>(item))
                        seed(trace->lines, walk);
                }
            }
        }
    }
    if (board->search_tree_manager == nullptr)
        return;
    if (board->search_tree_manager->default_tree != nullptr)
        seed_tree(board->search_tree_manager->default_tree->root, walk);
    if (board->search_tree_manager->compensated_search_trees == nullptr)
        return;
    for (auto* tree : java::iterate(board->search_tree_manager->compensated_search_trees)) {
        if (tree != nullptr)
            seed_tree(tree->root, walk);
    }
}

struct Agg {
    void* a;
    void* b;
    long n;
};

struct Key {
    void* a;
    void* b;
    bool operator==(const Key& o) const { return a == o.a && b == o.b; }
};

struct Hash {
    std::size_t operator()(const Key& k) const
    {
        return std::hash<void*>()(k.a) ^ (std::hash<void*>()(k.b) << 1);
    }
};

struct ClassStat {
    std::size_t live = 0;
    std::size_t marked = 0;
    std::size_t orphan = 0;
    std::size_t roots = 0;
    std::unordered_map<Key, long, Hash> stacks;
};

void note_stack(std::unordered_map<Key, long, Hash>& stacks, debugMemoryLeak* obj)
{
    void* a = nullptr;
    void* b = nullptr;
    obj->root_callers(&a, &b);
    ++stacks[Key{a, b}];
}

void print_stacks(const std::unordered_map<Key, long, Hash>& stacks)
{
    Agg top[4] = {};
    for (const auto& row : stacks) {
        if (row.second <= top[3].n)
            continue;
        int place = 3;
        while (place > 0 && row.second > top[place - 1].n)
            --place;
        for (int j = 3; j > place; --j)
            top[j] = top[j - 1];
        top[place] = Agg{row.first.a, row.first.b, row.second};
    }
    for (int i = 0; i < 4; ++i) {
        if (top[i].n == 0)
            break;
        std::fprintf(stderr, " %ld@%p/%p", top[i].n, top[i].a, top[i].b);
    }
}
}

debugMemoryLeak::Mark::Mark(void* walk)
    : walk_(walk)
{
}

void debugMemoryLeak::Mark::edge(debugMemoryLeak* target)
{
    if (target == nullptr)
        return;
    auto* walk = static_cast<Walk*>(walk_);
    if (walk->incoming != nullptr && walk->source != nullptr && walk->source != target)
        ++(*walk->incoming)[target];
    if (walk->marked == nullptr)
        return;
    if (walk->marked->insert(target).second) {
        walk->queue->push_back(target);
        if (walk->parent != nullptr && walk->source != nullptr)
            (*walk->parent)[target] = walk->source;
    }
}

debugMemoryLeak::debugMemoryLeak()
{
    if (!enabled())
        return;
#ifndef WINDOWS
    void* st[6] = {};
    int got = backtrace(st, 6);
    caller_[0] = got > 3 ? st[3] : nullptr;
    caller_[1] = got > 4 ? st[4] : nullptr;
#endif
    live_set().insert(this);
}

debugMemoryLeak::debugMemoryLeak(const debugMemoryLeak&)
    : debugMemoryLeak()
{
}

debugMemoryLeak& debugMemoryLeak::operator=(const debugMemoryLeak&)
{
    return *this;
}

debugMemoryLeak::~debugMemoryLeak()
{
    if (enabled())
        live_set().erase(this);
}

void debugMemoryLeak::trace(Mark&)
{
}

const char* debugMemoryLeak::type_name() const
{
    return "object";
}

void debugMemoryLeak::mark_reachable(board::BasicBoard* board, std::unordered_set<debugMemoryLeak*>& marked,
    std::unordered_map<debugMemoryLeak*, debugMemoryLeak*>* parent)
{
    std::vector<debugMemoryLeak*> queue;
    Walk walk;
    walk.marked = &marked;
    walk.queue = &queue;
    walk.parent = parent;
    seed(dynamic_cast<debugMemoryLeak*>(geometry::planar::IntBox::EMPTY), walk);
    seed(dynamic_cast<debugMemoryLeak*>(geometry::planar::IntOctagon::EMPTY), walk);
    seed(dynamic_cast<debugMemoryLeak*>(geometry::planar::Simplex::EMPTY), walk);
    seed(dynamic_cast<debugMemoryLeak*>(geometry::planar::Direction::NULL_), walk);
    seed(dynamic_cast<debugMemoryLeak*>(geometry::planar::Side::ON_THE_LEFT), walk);
    seed(dynamic_cast<debugMemoryLeak*>(geometry::planar::Side::ON_THE_RIGHT), walk);
    seed(dynamic_cast<debugMemoryLeak*>(geometry::planar::Side::COLLINEAR), walk);
    seed(dynamic_cast<debugMemoryLeak*>(geometry::planar::Vector::ZERO), walk);
    if (board != nullptr)
        seed_board(board, walk);
    for (debugMemoryLeak* obj : keep_list())
        seed(obj, walk);
    for (debugMemoryLeak* obj : hold_list())
        seed(obj, walk);
    for (std::size_t i = 0; i < queue.size(); ++i) {
        walk.source = queue[i];
        debugMemoryLeak::Mark mark(&walk);
        queue[i]->trace(mark);
    }
}

const char* item_kind(board::Item* item)
{
    if (dynamic_cast<board::Pin*>(item))
        return "Pin";
    if (dynamic_cast<board::Via*>(item))
        return "Via";
    if (dynamic_cast<board::PolylineTrace*>(item))
        return "PolylineTrace";
    if (dynamic_cast<board::BoardOutline*>(item))
        return "BoardOutline";
    if (dynamic_cast<board::ComponentOutline*>(item))
        return "ComponentOutline";
    if (dynamic_cast<board::ObstacleArea*>(item))
        return "ObstacleArea";
    return "Item";
}

void print_geom_node(debugMemoryLeak* obj, const std::unordered_map<debugMemoryLeak*, std::vector<debugMemoryLeak*>>& children, int depth)
{
    for (int i = 0; i < depth; ++i)
        std::fputc(' ', stderr);
    std::fprintf(stderr, "geom %s addr=%p status=in-use\n", obj->type_name(), static_cast<void*>(obj));
    auto it = children.find(obj);
    if (it == children.end())
        return;
    for (debugMemoryLeak* child : it->second)
        print_geom_node(child, children, depth + 1);
}

void debugMemoryLeak::dump_tree(board::BasicBoard* board)
{
    if (!enabled()) {
        std::fprintf(stderr, "debugMemoryLeak: objects are only recorded with FR_DEBUG_LEAKS set\n");
        return;
    }
    std::unordered_set<debugMemoryLeak*> marked;
    std::unordered_map<debugMemoryLeak*, debugMemoryLeak*> parent;
    mark_reachable(board, marked, &parent);

    std::fprintf(stderr, "designtree board=%p\n", static_cast<void*>(board));
    if (board != nullptr && board->get_items() != nullptr) {
        for (auto* item : java::iterate(board->get_items())) {
            if (item == nullptr)
                continue;
            std::fprintf(stderr, " design-item kind=%s addr=%p\n", item_kind(item), static_cast<void*>(item));
            if (auto* trace = dynamic_cast<board::PolylineTrace*>(item))
                std::fprintf(stderr, "  trace-lines addr=%p\n", static_cast<void*>(trace->lines));
        }
    }

    std::unordered_map<debugMemoryLeak*, std::vector<debugMemoryLeak*>> children;
    std::vector<debugMemoryLeak*> roots;
    for (debugMemoryLeak* obj : marked) {
        auto it = parent.find(obj);
        if (it == parent.end() || it->second == nullptr)
            roots.push_back(obj);
        else
            children[it->second].push_back(obj);
    }
    std::fprintf(stderr, "designtree-geom marked=%zu\n", marked.size());
    for (debugMemoryLeak* root : roots)
        print_geom_node(root, children, 1);

    std::unordered_map<std::string, std::vector<debugMemoryLeak*>> in_use;
    std::unordered_map<std::string, std::vector<debugMemoryLeak*>> orphan;
    for (debugMemoryLeak* obj : live_set()) {
        const char* name = obj->type_name();
        if (marked.count(obj) != 0)
            in_use[name].push_back(obj);
        else
            orphan[name].push_back(obj);
    }
    std::unordered_set<std::string> classes;
    for (const auto& row : in_use)
        classes.insert(row.first);
    for (const auto& row : orphan)
        classes.insert(row.first);
    std::fprintf(stderr, "cleanup live=%zu marked=%zu\n", live_set().size(), marked.size());
    for (const std::string& name : classes) {
        const std::vector<debugMemoryLeak*>& used = in_use[name];
        const std::vector<debugMemoryLeak*>& dead = orphan[name];
        std::fprintf(stderr, "cleanup-class %s in-use=%zu orphan=%zu\n",
            name.c_str(), used.size(), dead.size());
        for (debugMemoryLeak* obj : used)
            std::fprintf(stderr, " cleanup addr=%p class=%s status=in-use\n", static_cast<void*>(obj), name.c_str());
        for (debugMemoryLeak* obj : dead)
            std::fprintf(stderr, " cleanup addr=%p class=%s status=orphan\n", static_cast<void*>(obj), name.c_str());
    }
}

void debugMemoryLeak::report(board::BasicBoard* board)
{
    if (!enabled()) {
        std::fprintf(stderr, "debugMemoryLeak: objects are only recorded with FR_DEBUG_LEAKS set\n");
        return;
    }
    std::unordered_set<debugMemoryLeak*> marked;
    mark_reachable(board, marked);

    std::unordered_map<debugMemoryLeak*, int> incoming;
    Walk edges;
    edges.incoming = &incoming;
    for (debugMemoryLeak* obj : live_set()) {
        if (marked.count(obj) == 0)
            continue;
        edges.source = obj;
        Mark mark(&edges);
        obj->trace(mark);
    }

    std::unordered_map<std::string, ClassStat> by_type;
    for (debugMemoryLeak* obj : live_set()) {
        ClassStat& stat = by_type[obj->type_name()];
        ++stat.live;
        if (marked.count(obj) != 0) {
            ++stat.marked;
            continue;
        }
        ++stat.orphan;
        if (incoming.count(obj) == 0) {
            ++stat.roots;
            note_stack(stat.stacks, obj);
        }
    }
    std::fprintf(stderr, "leakbase %p classes=%zu live=%zu marked=%zu\n",
        (void*)&debugMemoryLeak::report, by_type.size(), live_set().size(), marked.size());
    for (const auto& row : by_type) {
        const ClassStat& stat = row.second;
        std::fprintf(stderr, "leakclass %s live=%zu marked=%zu orphan=%zu roots=%zu",
            row.first.c_str(), stat.live, stat.marked, stat.orphan, stat.roots);
        print_stacks(stat.stacks);
        std::fprintf(stderr, "\n");
    }
}

void debugMemoryLeak::keep(debugMemoryLeak* obj)
{
    if (obj != nullptr)
        keep_list().push_back(obj);
}

void debugMemoryLeak::clear_keep()
{
    keep_list().clear();
}

void debugMemoryLeak::hold(debugMemoryLeak* obj)
{
    if (obj != nullptr)
        hold_list().push_back(obj);
}

