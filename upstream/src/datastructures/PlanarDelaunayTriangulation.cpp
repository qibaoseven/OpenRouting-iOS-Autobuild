#include "datastructures/PlanarDelaunayTriangulation.h"
#include "datastructures/fr_package.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Limits.h"

namespace datastructures {
int32_t PlanarDelaunayTriangulation::seed = 99;

java::util::Random* PlanarDelaunayTriangulation::random_generator = new java::util::Random(PlanarDelaunayTriangulation::seed);

PlanarDelaunayTriangulation::PlanarDelaunayTriangulation(java::util::Collection<datastructures::PlanarDelaunayTriangulation_Storable*>* p_object_list) {
    this->last_edge_id_no = 0;
    java::util::LinkedList<datastructures::PlanarDelaunayTriangulation_Corner*>* corner_list = java::narrow<java::util::LinkedList<datastructures::PlanarDelaunayTriangulation_Corner*>*>(new java::util::LinkedList<datastructures::PlanarDelaunayTriangulation_Corner*>());
    for (auto* fr_fe_curr_object : java::iterate(p_object_list)) {
        datastructures::PlanarDelaunayTriangulation_Storable* curr_object = java::narrow<datastructures::PlanarDelaunayTriangulation_Storable*>(fr_fe_curr_object);
{
        java::Array<geometry::planar::Point*> curr_corners = curr_object->get_triangulation_corners();
        for (auto* fr_fe_curr_corner : java::iterate(curr_corners)) {
            geometry::planar::Point* curr_corner = java::narrow<geometry::planar::Point*>(fr_fe_curr_corner);
{
            corner_list->add(new datastructures::PlanarDelaunayTriangulation_Corner(curr_object, curr_corner));
        }
        }
    }
    }
    random_generator->setSeed(this->seed);
    java::util::Collections::shuffle(corner_list, this->random_generator);
    int32_t bounding_coor = java::fr_num(geometry::planar::Limits::CRIT_INT);
    java::Array<datastructures::PlanarDelaunayTriangulation_Corner*> bounding_corners = java::Array<datastructures::PlanarDelaunayTriangulation_Corner*>(3);
    (java::fr_assign(bounding_corners[0], new datastructures::PlanarDelaunayTriangulation_Corner(nullptr, new geometry::planar::IntPoint(bounding_coor, 0))));
    (java::fr_assign(bounding_corners[1], new datastructures::PlanarDelaunayTriangulation_Corner(nullptr, new geometry::planar::IntPoint(0, bounding_coor))));
    (java::fr_assign(bounding_corners[2], new datastructures::PlanarDelaunayTriangulation_Corner(nullptr, new geometry::planar::IntPoint(-bounding_coor, -bounding_coor))));
    java::Array<datastructures::PlanarDelaunayTriangulation_Edge*> edge_lines = java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3);
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        (java::fr_assign(edge_lines[i], new datastructures::PlanarDelaunayTriangulation_Edge(this, bounding_corners[i], bounding_corners[(i + 1)])));
    }
    (java::fr_assign(edge_lines[2], new datastructures::PlanarDelaunayTriangulation_Edge(this, bounding_corners[2], bounding_corners[0])));
    datastructures::PlanarDelaunayTriangulation_Triangle* start_triangle = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new datastructures::PlanarDelaunayTriangulation_Triangle(this, edge_lines, nullptr));
    for (auto* fr_fe_curr_edge : java::iterate(edge_lines)) {
        datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(fr_fe_curr_edge);
{
        curr_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(start_triangle));
    }
    }
    (java::fr_assign(this->search_graph, new datastructures::PlanarDelaunayTriangulation_TriangleGraph(start_triangle)));
    (java::fr_assign(this->degenerate_edges, new java::util::LinkedList<datastructures::PlanarDelaunayTriangulation_Edge*>()));
    for (auto* fr_fe_curr_corner : java::iterate(corner_list)) {
        datastructures::PlanarDelaunayTriangulation_Corner* curr_corner = java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(fr_fe_curr_corner);
{
        datastructures::PlanarDelaunayTriangulation_Triangle* triangle_to_split = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(this->search_graph->position_locate(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_corner)));
        this->split(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(triangle_to_split), java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_corner));
    }
    }
}

PlanarDelaunayTriangulation::PlanarDelaunayTriangulation() {
    this->last_edge_id_no = 0;
}

java::util::Collection<datastructures::PlanarDelaunayTriangulation_ResultEdge*>* PlanarDelaunayTriangulation::get_edge_lines() {
    java::util::Collection<datastructures::PlanarDelaunayTriangulation_ResultEdge*>* result = java::narrow<java::util::Collection<datastructures::PlanarDelaunayTriangulation_ResultEdge*>*>(new java::util::LinkedList<datastructures::PlanarDelaunayTriangulation_ResultEdge*>());
    for (auto* fr_fe_curr_edge : java::iterate(this->degenerate_edges)) {
        datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(fr_fe_curr_edge);
{
        result->add(new datastructures::PlanarDelaunayTriangulation_ResultEdge(curr_edge->start_corner->coor, curr_edge->start_corner->object, curr_edge->end_corner->coor, curr_edge->end_corner->object));
    }
    }
    if ((!java::fr_eq(this->search_graph->anchor, nullptr))) {
        java::util::TreeSet<datastructures::PlanarDelaunayTriangulation_Edge*>* result_edges = java::narrow<java::util::TreeSet<datastructures::PlanarDelaunayTriangulation_Edge*>*>(new java::util::TreeSet<datastructures::PlanarDelaunayTriangulation_Edge*>());
        this->search_graph->anchor->get_leaf_edges(result_edges);
        for (auto* fr_fe_curr_edge : java::iterate(result_edges)) {
            datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(fr_fe_curr_edge);
{
            result->add(new datastructures::PlanarDelaunayTriangulation_ResultEdge(curr_edge->start_corner->coor, curr_edge->start_corner->object, curr_edge->end_corner->coor, curr_edge->end_corner->object));
        }
        }
    }
    return java::narrow<java::util::Collection<datastructures::PlanarDelaunayTriangulation_ResultEdge*>*>(result);
}

bool PlanarDelaunayTriangulation::split(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle, datastructures::PlanarDelaunayTriangulation_Corner* p_corner) {
    datastructures::PlanarDelaunayTriangulation_Edge* containing_edge = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(p_triangle->edge_lines[i]);
        geometry::planar::Side* curr_side = nullptr;
        if (java::fr_eq(curr_edge->left_triangle, p_triangle)) {
            (java::fr_assign(curr_side, p_corner->side_of(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->start_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->end_corner))));
        } else {
            (java::fr_assign(curr_side, p_corner->side_of(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->end_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->start_corner))));
        }
        if (java::fr_eq(curr_side, geometry::planar::Side::ON_THE_RIGHT)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x61\x72\x44\x65\x6c\x61\x75\x6e\x61\x79\x54\x72\x69\x61\x6e\x67\x75\x6c\x61\x74\x69\x6f\x6e\x2e\x73\x70\x6c\x69\x74\x3a\x20\x70\x5f\x63\x6f\x72\x6e\x65\x72\x20\x69\x73\x20\x6f\x75\x74\x73\x69\x64\x65", 54));
            return java::fr_num(false);
        } else         if (java::fr_eq(curr_side, geometry::planar::Side::COLLINEAR)) {
            if ((!java::fr_eq(containing_edge, nullptr))) {
                datastructures::PlanarDelaunayTriangulation_Corner* common_corner = java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->common_corner(java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(containing_edge)));
                if (java::fr_eq(common_corner, nullptr)) {
                    java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x61\x72\x44\x65\x6c\x61\x75\x6e\x61\x79\x54\x72\x69\x61\x6e\x67\x75\x6c\x61\x74\x69\x6f\x6e\x2e\x73\x70\x6c\x69\x74\x3a\x20\x63\x6f\x6d\x6d\x6f\x6e\x20\x63\x6f\x72\x6e\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 57));
                    return java::fr_num(false);
                }
                if (java::fr_eq(p_corner->object, common_corner->object)) {
                    return java::fr_num(false);
                }
                this->degenerate_edges->add(new datastructures::PlanarDelaunayTriangulation_Edge(this, p_corner, common_corner));
                return java::fr_num(true);
            }
            (java::fr_assign(containing_edge, curr_edge));
        }
    }
    if (java::fr_eq(containing_edge, nullptr)) {
        java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*> new_triangles = p_triangle->split_at_inner_point(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner));
        if (java::fr_eq(new_triangles, nullptr)) {
            return java::fr_num(false);
        }
        for (auto* fr_fe_curr_triangle : java::iterate(new_triangles)) {
            datastructures::PlanarDelaunayTriangulation_Triangle* curr_triangle = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(fr_fe_curr_triangle);
{
            this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(curr_triangle), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_triangle));
        }
        }
        for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
            this->legalize_edge(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(p_triangle->edge_lines[i]));
        }
    } else {
        datastructures::PlanarDelaunayTriangulation_Triangle* neighbour_to_split = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(containing_edge->other_neighbour(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_triangle)));
        java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*> new_triangles = p_triangle->split_at_border_point(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(neighbour_to_split));
        if (java::fr_eq(new_triangles, nullptr)) {
            return java::fr_num(false);
        }
        this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[0]), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_triangle));
        this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[1]), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_triangle));
        this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[2]), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(neighbour_to_split));
        this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[3]), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(neighbour_to_split));
        for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
            datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(p_triangle->edge_lines[i]);
            if ((!java::fr_eq(curr_edge, containing_edge))) {
                this->legalize_edge(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(curr_edge));
            }
        }
        for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
            datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(neighbour_to_split->edge_lines[i]);
            if ((!java::fr_eq(curr_edge, containing_edge))) {
                this->legalize_edge(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(curr_edge));
            }
        }
    }
    return java::fr_num(true);
}

bool PlanarDelaunayTriangulation::legalize_edge(datastructures::PlanarDelaunayTriangulation_Corner* p_corner, datastructures::PlanarDelaunayTriangulation_Edge* p_edge) {
    if (p_edge->is_legal()) {
        return java::fr_num(false);
    }
    datastructures::PlanarDelaunayTriangulation_Triangle* triangle_to_change = nullptr;
    if (java::fr_eq(p_edge->left_triangle->opposite_corner(java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(p_edge)), p_corner)) {
        (java::fr_assign(triangle_to_change, p_edge->right_triangle));
    } else     if (java::fr_eq(p_edge->right_triangle->opposite_corner(java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(p_edge)), p_corner)) {
        (java::fr_assign(triangle_to_change, p_edge->left_triangle));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x61\x72\x44\x65\x6c\x61\x75\x6e\x61\x79\x54\x72\x69\x61\x6e\x67\x75\x6c\x61\x74\x69\x6f\x6e\x2e\x6c\x65\x67\x61\x6c\x69\x7a\x65\x5f\x65\x64\x67\x65\x3a\x20\x65\x64\x67\x65\x20\x6c\x69\x6e\x65\x73\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x61\x6e\x74", 66));
        return java::fr_num(false);
    }
    datastructures::PlanarDelaunayTriangulation_Edge* flipped_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(p_edge->flip());
    this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(flipped_edge->left_triangle), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_edge->left_triangle));
    this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(flipped_edge->right_triangle), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_edge->left_triangle));
    this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(flipped_edge->left_triangle), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_edge->right_triangle));
    this->search_graph->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(flipped_edge->right_triangle), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_edge->right_triangle));
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(triangle_to_change->edge_lines[i]);
        if ((!java::fr_eq(curr_edge, p_edge))) {
            this->legalize_edge(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(curr_edge));
        }
    }
    return java::fr_num(true);
}

bool PlanarDelaunayTriangulation::validate() {
    bool result = java::fr_num(this->search_graph->anchor->validate());
    if (java::fr_eq(result, true)) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x65\x6c\x61\x75\x6e\x79\x20\x74\x72\x69\x61\x6e\x67\x75\x6c\x61\x74\x69\x6f\x6e\x20\x63\x68\x65\x63\x6b\x20\x70\x61\x73\x73\x65\x64\x20\x6f\x6b", 37));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x44\x65\x6c\x61\x75\x6e\x79\x20\x74\x72\x69\x61\x6e\x67\x75\x6c\x61\x74\x69\x6f\x6e\x20\x63\x68\x65\x63\x6b\x20\x68\x61\x73\x20\x64\x65\x74\x65\x63\x74\x65\x64\x20\x70\x72\x6f\x62\x6c\x65\x6d\x73", 49));
    }
    return java::fr_num(result);
}

int32_t PlanarDelaunayTriangulation::new_edge_id_no() {
    ++this->last_edge_id_no;
    return java::fr_num(this->last_edge_id_no);
}



PlanarDelaunayTriangulation_ResultEdge::PlanarDelaunayTriangulation_ResultEdge(geometry::planar::Point* p_start_point, datastructures::PlanarDelaunayTriangulation_Storable* p_start_object, geometry::planar::Point* p_end_point, datastructures::PlanarDelaunayTriangulation_Storable* p_end_object) {
    (java::fr_assign(this->start_point, p_start_point));
    (java::fr_assign(this->start_object, p_start_object));
    (java::fr_assign(this->end_point, p_end_point));
    (java::fr_assign(this->end_object, p_end_object));
}

PlanarDelaunayTriangulation_Corner::PlanarDelaunayTriangulation_Corner(datastructures::PlanarDelaunayTriangulation_Storable* p_object, geometry::planar::Point* p_coor) {
    (java::fr_assign(this->object, p_object));
    (java::fr_assign(this->coor, p_coor));
}

geometry::planar::Side* PlanarDelaunayTriangulation_Corner::side_of(datastructures::PlanarDelaunayTriangulation_Corner* p_1, datastructures::PlanarDelaunayTriangulation_Corner* p_2) {
    return java::narrow<geometry::planar::Side*>(this->coor->side_of(java::narrow<geometry::planar::Point*>(p_1->coor), java::narrow<geometry::planar::Point*>(p_2->coor)));
}

PlanarDelaunayTriangulation_Edge::PlanarDelaunayTriangulation_Edge(datastructures::PlanarDelaunayTriangulation* p_this$0, datastructures::PlanarDelaunayTriangulation_Corner* p_start_corner, datastructures::PlanarDelaunayTriangulation_Corner* p_end_corner) : this$0(p_this$0) {
    this->left_triangle = nullptr;
    this->right_triangle = nullptr;
    (java::fr_assign(this->start_corner, p_start_corner));
    (java::fr_assign(this->end_corner, p_end_corner));
    (java::fr_assign(this->id_no, this$0->new_edge_id_no()));
}

PlanarDelaunayTriangulation_Edge::PlanarDelaunayTriangulation_Edge() {
    this->left_triangle = nullptr;
    this->right_triangle = nullptr;
}

int32_t PlanarDelaunayTriangulation_Edge::compareTo(datastructures::PlanarDelaunayTriangulation_Edge* p_other) {
    return java::fr_num((this->id_no - p_other->id_no));
}

void PlanarDelaunayTriangulation_Edge::set_left_triangle(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle) {
    (java::fr_assign(this->left_triangle, p_triangle));
}

datastructures::PlanarDelaunayTriangulation_Triangle* PlanarDelaunayTriangulation_Edge::get_left_triangle() {
    return java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(this->left_triangle);
}

void PlanarDelaunayTriangulation_Edge::set_right_triangle(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle) {
    (java::fr_assign(this->right_triangle, p_triangle));
}

datastructures::PlanarDelaunayTriangulation_Triangle* PlanarDelaunayTriangulation_Edge::get_right_triangle() {
    return java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(this->right_triangle);
}

datastructures::PlanarDelaunayTriangulation_Corner* PlanarDelaunayTriangulation_Edge::common_corner(datastructures::PlanarDelaunayTriangulation_Edge* p_other) {
    datastructures::PlanarDelaunayTriangulation_Corner* result = nullptr;
    if ((p_other->start_corner->equals(this->start_corner) || p_other->end_corner->equals(this->start_corner))) {
        (java::fr_assign(result, this->start_corner));
    } else     if ((p_other->start_corner->equals(this->end_corner) || p_other->end_corner->equals(this->end_corner))) {
        (java::fr_assign(result, this->end_corner));
    }
    return java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(result);
}

datastructures::PlanarDelaunayTriangulation_Triangle* PlanarDelaunayTriangulation_Edge::other_neighbour(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle) {
    datastructures::PlanarDelaunayTriangulation_Triangle* result = nullptr;
    if (java::fr_eq(p_triangle, this->left_triangle)) {
        (java::fr_assign(result, this->right_triangle));
    } else     if (java::fr_eq(p_triangle, this->right_triangle)) {
        (java::fr_assign(result, this->left_triangle));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x45\x64\x67\x65\x2e\x6f\x74\x68\x65\x72\x5f\x6e\x65\x69\x67\x68\x62\x6f\x75\x72\x3a\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x61\x6e\x74\x20\x6e\x65\x69\x67\x62\x6f\x75\x72\x20\x74\x72\x69\x61\x6e\x67\x6c\x65", 52));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(result);
}

bool PlanarDelaunayTriangulation_Edge::is_legal() {
    if ((java::fr_eq(this->left_triangle, nullptr) || java::fr_eq(this->right_triangle, nullptr))) {
        return java::fr_num(true);
    }
    datastructures::PlanarDelaunayTriangulation_Corner* left_opposite_corner = java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(this->left_triangle->opposite_corner(java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this)));
    datastructures::PlanarDelaunayTriangulation_Corner* right_opposite_corner = java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(this->right_triangle->opposite_corner(java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this)));
    geometry::planar::FloatPoint* right_f = right_opposite_corner->coor->to_float();
    geometry::planar::FloatPoint* start_f = this->start_corner->coor->to_float();
    geometry::planar::FloatPoint* left_f = left_opposite_corner->coor->to_float();
    geometry::planar::FloatPoint* end_f = this->end_corner->coor->to_float();
    bool inside_circle = java::fr_num(right_f->inside_circle(start_f, left_f, end_f));
    delete right_f;
    delete start_f;
    delete left_f;
    delete end_f;
    return java::fr_num(!inside_circle);
}

datastructures::PlanarDelaunayTriangulation_Edge* PlanarDelaunayTriangulation_Edge::flip() {
    datastructures::PlanarDelaunayTriangulation_Edge* flipped_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(new datastructures::PlanarDelaunayTriangulation_Edge(this$0, this->right_triangle->opposite_corner(java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this)), this->left_triangle->opposite_corner(java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this))));
    datastructures::PlanarDelaunayTriangulation_Triangle* first_parent = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(this->left_triangle);
    int32_t left_index = java::fr_num(-1);
    int32_t right_index = java::fr_num(-1);
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        if (java::fr_eq(this->left_triangle->edge_lines[i], this)) {
            (java::fr_assign(left_index, i));
        }
        if (java::fr_eq(this->right_triangle->edge_lines[i], this)) {
            (java::fr_assign(right_index, i));
        }
    }
    if (((java::fr_cmp(left_index, 0) < 0) || (java::fr_cmp(right_index, 0) < 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x45\x64\x67\x65\x2e\x66\x6c\x69\x70\x3a\x20\x65\x64\x67\x65\x20\x6c\x69\x6e\x65\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x61\x6e\x74", 33));
        return nullptr;
    }
    datastructures::PlanarDelaunayTriangulation_Edge* left_prev_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->left_triangle->edge_lines[java::fr_mod((left_index + 2), 3)]);
    datastructures::PlanarDelaunayTriangulation_Edge* left_next_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->left_triangle->edge_lines[java::fr_mod((left_index + 1), 3)]);
    datastructures::PlanarDelaunayTriangulation_Edge* right_prev_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->right_triangle->edge_lines[java::fr_mod((right_index + 2), 3)]);
    datastructures::PlanarDelaunayTriangulation_Edge* right_next_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->right_triangle->edge_lines[java::fr_mod((right_index + 1), 3)]);
    java::Array<datastructures::PlanarDelaunayTriangulation_Edge*> curr_edge_lines = java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3);
    (java::fr_assign(curr_edge_lines[0], flipped_edge));
    (java::fr_assign(curr_edge_lines[1], left_prev_edge));
    (java::fr_assign(curr_edge_lines[2], right_next_edge));
    datastructures::PlanarDelaunayTriangulation_Triangle* new_left_triangle = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, first_parent));
    (java::fr_assign(flipped_edge->left_triangle, new_left_triangle));
    if (java::fr_eq(left_prev_edge->left_triangle, this->left_triangle)) {
        (java::fr_assign(left_prev_edge->left_triangle, new_left_triangle));
    } else {
        (java::fr_assign(left_prev_edge->right_triangle, new_left_triangle));
    }
    if (java::fr_eq(right_next_edge->left_triangle, this->right_triangle)) {
        (java::fr_assign(right_next_edge->left_triangle, new_left_triangle));
    } else {
        (java::fr_assign(right_next_edge->right_triangle, new_left_triangle));
    }
    (java::fr_assign(curr_edge_lines, java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3)));
    (java::fr_assign(curr_edge_lines[0], flipped_edge));
    (java::fr_assign(curr_edge_lines[1], right_prev_edge));
    (java::fr_assign(curr_edge_lines[2], left_next_edge));
    datastructures::PlanarDelaunayTriangulation_Triangle* new_right_triangle = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, first_parent));
    (java::fr_assign(flipped_edge->right_triangle, new_right_triangle));
    if (java::fr_eq(right_prev_edge->left_triangle, this->right_triangle)) {
        (java::fr_assign(right_prev_edge->left_triangle, new_right_triangle));
    } else {
        (java::fr_assign(right_prev_edge->right_triangle, new_right_triangle));
    }
    if (java::fr_eq(left_next_edge->left_triangle, this->left_triangle)) {
        (java::fr_assign(left_next_edge->left_triangle, new_right_triangle));
    } else {
        (java::fr_assign(left_next_edge->right_triangle, new_right_triangle));
    }
    return java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(flipped_edge);
}

bool PlanarDelaunayTriangulation_Edge::validate() {
    bool result = java::fr_num(true);
    if (java::fr_eq(this->left_triangle, nullptr)) {
        if (((!java::fr_eq(this->start_corner->object, nullptr)) || (!java::fr_eq(this->end_corner->object, nullptr)))) {
            java::lang::System::out.println(QString::fromUtf8("\x45\x64\x67\x65\x2e\x76\x61\x6c\x69\x64\x61\x74\x65\x3a\x20\x6c\x65\x66\x74\x20\x74\x72\x69\x61\x6e\x67\x6c\x65\x20\x6d\x61\x79\x20\x62\x65\x20\x6e\x75\x6c\x6c\x20\x6f\x6e\x6c\x79\x20\x66\x6f\x72\x20\x62\x6f\x75\x6e\x64\x69\x6e\x67\x20\x65\x64\x67\x65\x73", 64));
            (java::fr_assign(result, false));
        }
    } else {
        bool found = java::fr_num(false);
        for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
            if (java::fr_eq(left_triangle->edge_lines[i], this)) {
                (java::fr_assign(found, true));
                break;
            }
        }
        if (!found) {
            java::lang::System::out.println(QString::fromUtf8("\x45\x64\x67\x65\x2e\x76\x61\x6c\x69\x64\x61\x74\x65\x3a\x20\x6c\x65\x66\x74\x20\x74\x72\x69\x61\x6e\x67\x6c\x65\x20\x64\x6f\x65\x73\x20\x6e\x6f\x74\x20\x63\x6f\x6e\x74\x61\x69\x6e\x20\x74\x68\x69\x73\x20\x65\x64\x67\x65", 55));
            (java::fr_assign(result, false));
        }
    }
    if (java::fr_eq(this->right_triangle, nullptr)) {
        if (((!java::fr_eq(this->start_corner->object, nullptr)) || (!java::fr_eq(this->end_corner->object, nullptr)))) {
            java::lang::System::out.println(QString::fromUtf8("\x45\x64\x67\x65\x2e\x76\x61\x6c\x69\x64\x61\x74\x65\x3a\x20\x72\x69\x67\x68\x74\x20\x74\x72\x69\x61\x6e\x67\x6c\x65\x20\x6d\x61\x79\x20\x62\x65\x20\x6e\x75\x6c\x6c\x20\x6f\x6e\x6c\x79\x20\x66\x6f\x72\x20\x62\x6f\x75\x6e\x64\x69\x6e\x67\x20\x65\x64\x67\x65\x73", 65));
            (java::fr_assign(result, false));
        }
    } else {
        bool found = java::fr_num(false);
        for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
            if (java::fr_eq(right_triangle->edge_lines[i], this)) {
                (java::fr_assign(found, true));
                break;
            }
        }
        if (!found) {
            java::lang::System::out.println(QString::fromUtf8("\x45\x64\x67\x65\x2e\x76\x61\x6c\x69\x64\x61\x74\x65\x3a\x20\x72\x69\x67\x68\x74\x20\x74\x72\x69\x61\x6e\x67\x6c\x65\x20\x64\x6f\x65\x73\x20\x6e\x6f\x74\x20\x63\x6f\x6e\x74\x61\x69\x6e\x20\x74\x68\x69\x73\x20\x65\x64\x67\x65", 56));
            (java::fr_assign(result, false));
        }
    }
    return java::fr_num(result);
}

PlanarDelaunayTriangulation_Triangle::PlanarDelaunayTriangulation_Triangle(datastructures::PlanarDelaunayTriangulation* p_this$0, java::Array<datastructures::PlanarDelaunayTriangulation_Edge*> p_edge_lines, datastructures::PlanarDelaunayTriangulation_Triangle* p_first_parent) : this$0(p_this$0) {
    this->is_on_the_left_of_edge_line = nullptr;
    (java::fr_assign(this->edge_lines, p_edge_lines));
    (java::fr_assign(this->children, new java::util::LinkedList<datastructures::PlanarDelaunayTriangulation_Triangle*>()));
    (java::fr_assign(this->first_parent, p_first_parent));
}

PlanarDelaunayTriangulation_Triangle::PlanarDelaunayTriangulation_Triangle() {
    this->is_on_the_left_of_edge_line = nullptr;
}

bool PlanarDelaunayTriangulation_Triangle::is_leaf() {
    return java::fr_num(this->children->isEmpty());
}

datastructures::PlanarDelaunayTriangulation_Corner* PlanarDelaunayTriangulation_Triangle::get_corner(int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, 3) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x2e\x67\x65\x74\x5f\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 38));
        return nullptr;
    }
    datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[p_no]);
    datastructures::PlanarDelaunayTriangulation_Corner* result = nullptr;
    if (java::fr_eq(curr_edge->left_triangle, this)) {
        (java::fr_assign(result, curr_edge->start_corner));
    } else     if (java::fr_eq(curr_edge->right_triangle, this)) {
        (java::fr_assign(result, curr_edge->end_corner));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x2e\x67\x65\x74\x5f\x63\x6f\x72\x6e\x65\x72\x3a\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x61\x6e\x74\x20\x65\x64\x67\x65\x20\x6c\x69\x6e\x65\x73", 44));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(result);
}

datastructures::PlanarDelaunayTriangulation_Corner* PlanarDelaunayTriangulation_Triangle::opposite_corner(datastructures::PlanarDelaunayTriangulation_Edge* p_edge_line) {
    int32_t edge_line_no = java::fr_num(-1);
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        if (java::fr_eq(this->edge_lines[i], p_edge_line)) {
            (java::fr_assign(edge_line_no, i));
            break;
        }
    }
    if ((java::fr_cmp(edge_line_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x2e\x6f\x70\x70\x6f\x73\x69\x74\x65\x5f\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x65\x64\x67\x65\x5f\x6c\x69\x6e\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 47));
        return nullptr;
    }
    datastructures::PlanarDelaunayTriangulation_Edge* next_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[java::fr_mod((edge_line_no + 1), 3)]);
    datastructures::PlanarDelaunayTriangulation_Corner* result = nullptr;
    if (java::fr_eq(next_edge->left_triangle, this)) {
        (java::fr_assign(result, next_edge->end_corner));
    } else {
        (java::fr_assign(result, next_edge->start_corner));
    }
    return java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(result);
}

bool PlanarDelaunayTriangulation_Triangle::contains(datastructures::PlanarDelaunayTriangulation_Corner* p_corner) {
    if (java::fr_eq(this->is_on_the_left_of_edge_line, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x2e\x63\x6f\x6e\x74\x61\x69\x6e\x73\x3a\x20\x61\x72\x72\x61\x79\x20\x69\x73\x5f\x6f\x6e\x5f\x74\x68\x65\x5f\x6c\x65\x66\x74\x5f\x6f\x66\x5f\x65\x64\x67\x65\x5f\x6c\x69\x6e\x65\x20\x6e\x6f\x74\x20\x69\x6e\x69\x74\x69\x61\x6c\x69\x7a\x65\x64", 68));
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[i]);
        geometry::planar::Side* curr_side = java::narrow<geometry::planar::Side*>(p_corner->side_of(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->start_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->end_corner)));
        if (this->is_on_the_left_of_edge_line[i]) {
            if (java::fr_eq(curr_side, geometry::planar::Side::ON_THE_RIGHT)) {
                return java::fr_num(false);
            }
        } else {
            if (java::fr_eq(curr_side, geometry::planar::Side::ON_THE_LEFT)) {
                return java::fr_num(false);
            }
        }
    }
    return java::fr_num(true);
}

void PlanarDelaunayTriangulation_Triangle::get_leaf_edges(java::util::TreeSet<datastructures::PlanarDelaunayTriangulation_Edge*>* p_result_edges) {
    if (this->is_leaf()) {
        for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
            datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[i]);
            if (((!java::fr_eq(curr_edge->start_corner->object, nullptr)) && (!java::fr_eq(curr_edge->end_corner->object, nullptr)))) {
                p_result_edges->add(curr_edge);
            }
        }
    } else {
        for (auto* fr_fe_curr_child : java::iterate(this->children)) {
            datastructures::PlanarDelaunayTriangulation_Triangle* curr_child = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(fr_fe_curr_child);
{
            if (java::fr_eq(curr_child->first_parent, this)) {
                curr_child->get_leaf_edges(p_result_edges);
            }
        }
        }
    }
}

java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*> PlanarDelaunayTriangulation_Triangle::split_at_inner_point(datastructures::PlanarDelaunayTriangulation_Corner* p_corner) {
    java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*> new_triangles = java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*>(3);
    java::Array<datastructures::PlanarDelaunayTriangulation_Edge*> new_edges = java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3);
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        (java::fr_assign(new_edges[i], new datastructures::PlanarDelaunayTriangulation_Edge(this$0, this->get_corner(java::fr_num(i)), p_corner)));
    }
    java::Array<datastructures::PlanarDelaunayTriangulation_Edge*> curr_edge_lines = java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3);
    (java::fr_assign(curr_edge_lines[0], this->edge_lines[0]));
    (java::fr_assign(curr_edge_lines[1], new datastructures::PlanarDelaunayTriangulation_Edge(this$0, this->get_corner(java::fr_num(1)), p_corner)));
    (java::fr_assign(curr_edge_lines[2], new datastructures::PlanarDelaunayTriangulation_Edge(this$0, p_corner, this->get_corner(java::fr_num(0)))));
    (java::fr_assign(new_triangles[0], new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, this)));
    (java::fr_assign(curr_edge_lines, java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3)));
    (java::fr_assign(curr_edge_lines[0], this->edge_lines[1]));
    (java::fr_assign(curr_edge_lines[1], new datastructures::PlanarDelaunayTriangulation_Edge(this$0, this->get_corner(java::fr_num(2)), p_corner)));
    (java::fr_assign(curr_edge_lines[2], new_triangles[0]->edge_lines[1]));
    (java::fr_assign(new_triangles[1], new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, this)));
    (java::fr_assign(curr_edge_lines, java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3)));
    (java::fr_assign(curr_edge_lines[0], this->edge_lines[2]));
    (java::fr_assign(curr_edge_lines[1], new_triangles[0]->edge_lines[2]));
    (java::fr_assign(curr_edge_lines[2], new_triangles[1]->edge_lines[1]));
    (java::fr_assign(new_triangles[2], new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, this)));
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(new_triangles[i]->edge_lines[0]);
        if (java::fr_eq(curr_edge->get_left_triangle(), this)) {
            curr_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[i]));
        } else {
            curr_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[i]));
        }
    }
    datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(new_triangles[0]->edge_lines[1]);
    curr_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[0]));
    curr_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[1]));
    (java::fr_assign(curr_edge, new_triangles[1]->edge_lines[1]));
    curr_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[1]));
    curr_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[2]));
    (java::fr_assign(curr_edge, new_triangles[2]->edge_lines[1]));
    curr_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[0]));
    curr_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[2]));
    return new_triangles;
}

java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*> PlanarDelaunayTriangulation_Triangle::split_at_border_point(datastructures::PlanarDelaunayTriangulation_Corner* p_corner, datastructures::PlanarDelaunayTriangulation_Triangle* p_neighbour_to_split) {
    java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*> new_triangles = java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*>(4);
    int32_t this_touching_edge_no = java::fr_num(-1);
    int32_t neigbbour_touching_edge_no = java::fr_num(-1);
    datastructures::PlanarDelaunayTriangulation_Edge* touching_edge = nullptr;
    datastructures::PlanarDelaunayTriangulation_Edge* other_touching_edge = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[i]);
        if (java::fr_eq(p_corner->side_of(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->start_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->end_corner)), geometry::planar::Side::COLLINEAR)) {
            (java::fr_assign(this_touching_edge_no, i));
            (java::fr_assign(touching_edge, curr_edge));
        }
        (java::fr_assign(curr_edge, p_neighbour_to_split->edge_lines[i]));
        if (java::fr_eq(p_corner->side_of(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->start_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(curr_edge->end_corner)), geometry::planar::Side::COLLINEAR)) {
            (java::fr_assign(neigbbour_touching_edge_no, i));
            (java::fr_assign(other_touching_edge, curr_edge));
        }
    }
    if (((java::fr_cmp(this_touching_edge_no, 0) < 0) || (java::fr_cmp(neigbbour_touching_edge_no, 0) < 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x2e\x73\x70\x6c\x69\x74\x5f\x61\x74\x5f\x62\x6f\x72\x64\x65\x72\x5f\x70\x6f\x69\x6e\x74\x3a\x20\x74\x6f\x75\x63\x68\x69\x6e\x67\x20\x65\x64\x67\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 55));
        return {};
    }
    if ((!java::fr_eq(touching_edge, other_touching_edge))) {
        java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x2e\x73\x70\x6c\x69\x74\x5f\x61\x74\x5f\x62\x6f\x72\x64\x65\x72\x5f\x70\x6f\x69\x6e\x74\x3a\x20\x65\x64\x67\x65\x73\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 50));
        return {};
    }
    datastructures::PlanarDelaunayTriangulation_Edge* first_common_new_edge = nullptr;
    datastructures::PlanarDelaunayTriangulation_Edge* second_common_new_edge = nullptr;
    if (java::fr_eq(this, touching_edge->left_triangle)) {
        (java::fr_assign(first_common_new_edge, new datastructures::PlanarDelaunayTriangulation_Edge(this$0, touching_edge->start_corner, p_corner)));
        (java::fr_assign(second_common_new_edge, new datastructures::PlanarDelaunayTriangulation_Edge(this$0, p_corner, touching_edge->end_corner)));
    } else {
        (java::fr_assign(first_common_new_edge, new datastructures::PlanarDelaunayTriangulation_Edge(this$0, touching_edge->end_corner, p_corner)));
        (java::fr_assign(second_common_new_edge, new datastructures::PlanarDelaunayTriangulation_Edge(this$0, p_corner, touching_edge->start_corner)));
    }
    datastructures::PlanarDelaunayTriangulation_Edge* prev_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[java::fr_mod((this_touching_edge_no + 2), 3)]);
    datastructures::PlanarDelaunayTriangulation_Edge* this_splitting_edge = nullptr;
    if (java::fr_eq(this, prev_edge->left_triangle)) {
        (java::fr_assign(this_splitting_edge, new datastructures::PlanarDelaunayTriangulation_Edge(this$0, p_corner, prev_edge->start_corner)));
    } else {
        (java::fr_assign(this_splitting_edge, new datastructures::PlanarDelaunayTriangulation_Edge(this$0, p_corner, prev_edge->end_corner)));
    }
    java::Array<datastructures::PlanarDelaunayTriangulation_Edge*> curr_edge_lines = java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3);
    (java::fr_assign(curr_edge_lines[0], prev_edge));
    (java::fr_assign(curr_edge_lines[1], first_common_new_edge));
    (java::fr_assign(curr_edge_lines[2], this_splitting_edge));
    (java::fr_assign(new_triangles[0], new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, this)));
    if (java::fr_eq(this, prev_edge->left_triangle)) {
        prev_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[0]));
    } else {
        prev_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[0]));
    }
    first_common_new_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[0]));
    this_splitting_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[0]));
    datastructures::PlanarDelaunayTriangulation_Edge* next_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[java::fr_mod((this_touching_edge_no + 1), 3)]);
    (java::fr_assign(curr_edge_lines, java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3)));
    (java::fr_assign(curr_edge_lines[0], this_splitting_edge));
    (java::fr_assign(curr_edge_lines[1], second_common_new_edge));
    (java::fr_assign(curr_edge_lines[2], next_edge));
    (java::fr_assign(new_triangles[1], new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, this)));
    this_splitting_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[1]));
    second_common_new_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[1]));
    if (java::fr_eq(this, next_edge->left_triangle)) {
        next_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[1]));
    } else {
        next_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[1]));
    }
    (java::fr_assign(next_edge, p_neighbour_to_split->edge_lines[java::fr_mod((neigbbour_touching_edge_no + 1), 3)]));
    datastructures::PlanarDelaunayTriangulation_Edge* neighbour_splitting_edge = nullptr;
    if (java::fr_eq(p_neighbour_to_split, next_edge->left_triangle)) {
        (java::fr_assign(neighbour_splitting_edge, new datastructures::PlanarDelaunayTriangulation_Edge(this$0, next_edge->end_corner, p_corner)));
    } else {
        (java::fr_assign(neighbour_splitting_edge, new datastructures::PlanarDelaunayTriangulation_Edge(this$0, next_edge->start_corner, p_corner)));
    }
    (java::fr_assign(curr_edge_lines, java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3)));
    (java::fr_assign(curr_edge_lines[0], neighbour_splitting_edge));
    (java::fr_assign(curr_edge_lines[1], first_common_new_edge));
    (java::fr_assign(curr_edge_lines[2], next_edge));
    (java::fr_assign(new_triangles[2], new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, p_neighbour_to_split)));
    neighbour_splitting_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[2]));
    first_common_new_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[2]));
    if (java::fr_eq(p_neighbour_to_split, next_edge->left_triangle)) {
        next_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[2]));
    } else {
        next_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[2]));
    }
    (java::fr_assign(prev_edge, p_neighbour_to_split->edge_lines[java::fr_mod((neigbbour_touching_edge_no + 2), 3)]));
    (java::fr_assign(curr_edge_lines, java::Array<datastructures::PlanarDelaunayTriangulation_Edge*>(3)));
    (java::fr_assign(curr_edge_lines[0], prev_edge));
    (java::fr_assign(curr_edge_lines[1], second_common_new_edge));
    (java::fr_assign(curr_edge_lines[2], neighbour_splitting_edge));
    (java::fr_assign(new_triangles[3], new datastructures::PlanarDelaunayTriangulation_Triangle(this$0, curr_edge_lines, p_neighbour_to_split)));
    if (java::fr_eq(p_neighbour_to_split, prev_edge->left_triangle)) {
        prev_edge->set_left_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[3]));
    } else {
        prev_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[3]));
    }
    second_common_new_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[3]));
    neighbour_splitting_edge->set_right_triangle(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(new_triangles[3]));
    return new_triangles;
}

bool PlanarDelaunayTriangulation_Triangle::validate() {
    bool result = java::fr_num(true);
    if (this->is_leaf()) {
        datastructures::PlanarDelaunayTriangulation_Edge* prev_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[2]);
        for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
            datastructures::PlanarDelaunayTriangulation_Edge* curr_edge = java::narrow<datastructures::PlanarDelaunayTriangulation_Edge*>(this->edge_lines[i]);
            if (!curr_edge->validate()) {
                (java::fr_assign(result, false));
            }
            datastructures::PlanarDelaunayTriangulation_Corner* prev_end_corner = nullptr;
            if (java::fr_eq(prev_edge->left_triangle, this)) {
                (java::fr_assign(prev_end_corner, prev_edge->end_corner));
            } else {
                (java::fr_assign(prev_end_corner, prev_edge->start_corner));
            }
            datastructures::PlanarDelaunayTriangulation_Corner* curr_start_corner = nullptr;
            if (java::fr_eq(curr_edge->left_triangle, this)) {
                (java::fr_assign(curr_start_corner, curr_edge->start_corner));
            } else             if (java::fr_eq(curr_edge->right_triangle, this)) {
                (java::fr_assign(curr_start_corner, curr_edge->end_corner));
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x2e\x76\x61\x6c\x69\x64\x61\x74\x65\x3a\x20\x65\x64\x67\x65\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 36));
                return java::fr_num(false);
            }
            if ((!java::fr_eq(curr_start_corner, prev_end_corner))) {
                java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x2e\x76\x61\x6c\x69\x64\x61\x74\x65\x3a\x20\x63\x6f\x72\x6e\x65\x72\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 38));
                (java::fr_assign(result, false));
            }
            (java::fr_assign(prev_edge, curr_edge));
        }
    } else {
        for (auto* fr_fe_curr_child : java::iterate(this->children)) {
            datastructures::PlanarDelaunayTriangulation_Triangle* curr_child = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(fr_fe_curr_child);
{
            if (java::fr_eq(curr_child->first_parent, this)) {
                curr_child->validate();
            }
        }
        }
    }
    return java::fr_num(result);
}

void PlanarDelaunayTriangulation_Triangle::initialize_is_on_the_left_of_edge_line_array() {
    if ((!java::fr_eq(this->is_on_the_left_of_edge_line, nullptr))) {
        return;
    }
    (java::fr_assign(this->is_on_the_left_of_edge_line, java::Array<bool>(3)));
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        (java::fr_assign(this->is_on_the_left_of_edge_line[i], java::fr_eq(this->edge_lines[i]->left_triangle, this)));
    }
}

PlanarDelaunayTriangulation_TriangleGraph::PlanarDelaunayTriangulation_TriangleGraph(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle) {
    this->anchor = nullptr;
    if ((!java::fr_eq(p_triangle, nullptr))) {
        this->insert(java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_triangle), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(nullptr));
    } else {
        (java::fr_assign(this->anchor, nullptr));
    }
}

PlanarDelaunayTriangulation_TriangleGraph::PlanarDelaunayTriangulation_TriangleGraph() {
    this->anchor = nullptr;
}

void PlanarDelaunayTriangulation_TriangleGraph::insert(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle, datastructures::PlanarDelaunayTriangulation_Triangle* p_parent) {
    p_triangle->initialize_is_on_the_left_of_edge_line_array();
    if (java::fr_eq(p_parent, nullptr)) {
        (java::fr_assign(this->anchor, p_triangle));
    } else {
        p_parent->children->add(p_triangle);
    }
}

datastructures::PlanarDelaunayTriangulation_Triangle* PlanarDelaunayTriangulation_TriangleGraph::position_locate(datastructures::PlanarDelaunayTriangulation_Corner* p_corner) {
    if (java::fr_eq(this->anchor, nullptr)) {
        return nullptr;
    }
    if (this->anchor->children->isEmpty()) {
        return java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(this->anchor);
    }
    for (auto* fr_fe_curr_child : java::iterate(this->anchor->children)) {
        datastructures::PlanarDelaunayTriangulation_Triangle* curr_child = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(fr_fe_curr_child);
{
        datastructures::PlanarDelaunayTriangulation_Triangle* result = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(this->position_locate_reku(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(curr_child)));
        if ((!java::fr_eq(result, nullptr))) {
            return java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(result);
        }
    }
    }
    java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x47\x72\x61\x70\x68\x2e\x70\x6f\x73\x69\x74\x69\x6f\x6e\x5f\x6c\x6f\x63\x61\x74\x65\x3a\x20\x63\x6f\x6e\x74\x61\x69\x6e\x69\x6e\x67\x20\x74\x72\x69\x61\x6e\x67\x6c\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 60));
    return nullptr;
}

datastructures::PlanarDelaunayTriangulation_Triangle* PlanarDelaunayTriangulation_TriangleGraph::position_locate_reku(datastructures::PlanarDelaunayTriangulation_Corner* p_corner, datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle) {
    if (!p_triangle->contains(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner))) {
        return nullptr;
    }
    if (p_triangle->is_leaf()) {
        return java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(p_triangle);
    }
    for (auto* fr_fe_curr_child : java::iterate(p_triangle->children)) {
        datastructures::PlanarDelaunayTriangulation_Triangle* curr_child = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(fr_fe_curr_child);
{
        datastructures::PlanarDelaunayTriangulation_Triangle* result = java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(this->position_locate_reku(java::narrow<datastructures::PlanarDelaunayTriangulation_Corner*>(p_corner), java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(curr_child)));
        if ((!java::fr_eq(result, nullptr))) {
            return java::narrow<datastructures::PlanarDelaunayTriangulation_Triangle*>(result);
        }
    }
    }
    java::lang::System::out.println(QString::fromUtf8("\x54\x72\x69\x61\x6e\x67\x6c\x65\x47\x72\x61\x70\x68\x2e\x70\x6f\x73\x69\x74\x69\x6f\x6e\x5f\x6c\x6f\x63\x61\x74\x65\x5f\x72\x65\x6b\x75\x3a\x20\x63\x6f\x6e\x74\x61\x69\x6e\x69\x6e\x67\x20\x74\x72\x69\x61\x6e\x67\x6c\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 65));
    return nullptr;
}
}
