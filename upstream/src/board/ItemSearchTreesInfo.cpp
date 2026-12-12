#include "board/ItemSearchTreesInfo.h"
#include "board/fr_package.h"
#include "datastructures/ShapeTree.h"
#include "geometry/planar/TileShape.h"
#include "datastructures/ShapeTree.h"
#include "geometry/planar/TileShape.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"
#include "geometry/planar/TmpObjects.h"

namespace board {
namespace {
bool tree_shape_reused(java::Array<geometry::planar::TileShape*> p_new_shapes, geometry::planar::TileShape* p_shape)
{
    if (p_new_shapes == nullptr)
        return false;
    for (int32_t i = 0; i < p_new_shapes.length; ++i) {
        if (p_new_shapes[i] == p_shape)
            return true;
    }
    return false;
}

void free_unreused_tree_shapes(java::Array<geometry::planar::TileShape*> p_old_shapes, java::Array<geometry::planar::TileShape*> p_new_shapes)
{
    if (p_old_shapes == nullptr)
        return;
    for (int32_t i = 0; i < p_old_shapes.length; ++i) {
        geometry::planar::TileShape* shape = p_old_shapes[i];
        if (shape == nullptr || tree_shape_reused(p_new_shapes, shape))
            continue;
        geometry::planar::free_offset_shape(shape);
    }
}
}
ItemSearchTreesInfo::ItemSearchTreesInfo() {
    (java::fr_assign(this->tree_list, new java::util::LinkedList<board::ItemSearchTreesInfo_SearchTreeInfo*>()));
}

java::Array<datastructures::ShapeTree_Leaf*> ItemSearchTreesInfo::get_tree_entries(datastructures::ShapeTree* p_tree) {
    for (auto* fr_fe_curr_tree_info : java::iterate(this->tree_list)) {
        board::ItemSearchTreesInfo_SearchTreeInfo* curr_tree_info = java::narrow<board::ItemSearchTreesInfo_SearchTreeInfo*>(fr_fe_curr_tree_info);
{
        if (java::fr_eq(curr_tree_info->tree, p_tree)) {
            return curr_tree_info->entry_arr;
        }
    }
    }
    return {};
}

void ItemSearchTreesInfo::set_tree_entries(java::Array<datastructures::ShapeTree_Leaf*> p_tree_entries, datastructures::ShapeTree* p_tree) {
    for (auto* fr_fe_curr_tree_info : java::iterate(this->tree_list)) {
        board::ItemSearchTreesInfo_SearchTreeInfo* curr_tree_info = java::narrow<board::ItemSearchTreesInfo_SearchTreeInfo*>(fr_fe_curr_tree_info);
{
        if (java::fr_eq(curr_tree_info->tree, p_tree)) {
            (java::fr_assign(curr_tree_info->entry_arr, p_tree_entries));
            return;
        }
    }
    }
    board::ItemSearchTreesInfo_SearchTreeInfo* new_tree_info = java::narrow<board::ItemSearchTreesInfo_SearchTreeInfo*>(new board::ItemSearchTreesInfo_SearchTreeInfo(p_tree));
    (java::fr_assign(new_tree_info->entry_arr, p_tree_entries));
    this->tree_list->add(new_tree_info);
}

java::Array<geometry::planar::TileShape*> ItemSearchTreesInfo::get_precalculated_tree_shapes(datastructures::ShapeTree* p_tree) {
    for (auto* fr_fe_curr_tree_info : java::iterate(this->tree_list)) {
        board::ItemSearchTreesInfo_SearchTreeInfo* curr_tree_info = java::narrow<board::ItemSearchTreesInfo_SearchTreeInfo*>(fr_fe_curr_tree_info);
{
        if (java::fr_eq(curr_tree_info->tree, p_tree)) {
            return curr_tree_info->precalculated_tree_shapes;
        }
    }
    }
    return {};
}

void ItemSearchTreesInfo::set_precalculated_tree_shapes(java::Array<geometry::planar::TileShape*> p_tile_shapes, datastructures::ShapeTree* p_tree) {
    for (auto* fr_fe_curr_tree_info : java::iterate(this->tree_list)) {
        board::ItemSearchTreesInfo_SearchTreeInfo* curr_tree_info = java::narrow<board::ItemSearchTreesInfo_SearchTreeInfo*>(fr_fe_curr_tree_info);
{
        if (java::fr_eq(curr_tree_info->tree, p_tree)) {
            free_unreused_tree_shapes(curr_tree_info->precalculated_tree_shapes, p_tile_shapes);
            (java::fr_assign(curr_tree_info->precalculated_tree_shapes, p_tile_shapes));
            return;
        }
    }
    }
    board::ItemSearchTreesInfo_SearchTreeInfo* new_tree_info = java::narrow<board::ItemSearchTreesInfo_SearchTreeInfo*>(new board::ItemSearchTreesInfo_SearchTreeInfo(p_tree));
    (java::fr_assign(new_tree_info->precalculated_tree_shapes, p_tile_shapes));
    this->tree_list->add(new_tree_info);
}

void ItemSearchTreesInfo::clear_precalculated_tree_shapes() {
    for (auto* fr_fe_curr_tree_info : java::iterate(this->tree_list)) {
        board::ItemSearchTreesInfo_SearchTreeInfo* curr_tree_info = java::narrow<board::ItemSearchTreesInfo_SearchTreeInfo*>(fr_fe_curr_tree_info);
{
        if (curr_tree_info->entry_arr == nullptr || curr_tree_info->entry_arr.length == 0) {
            java::Array<geometry::planar::TileShape*> shapes = curr_tree_info->precalculated_tree_shapes;
            for (int32_t i = 0; i < shapes.length; ++i)
                geometry::planar::free_offset_shape(shapes[i]);
        }
        (java::fr_assign(curr_tree_info->precalculated_tree_shapes, nullptr));
    }
    }
}

ItemSearchTreesInfo_SearchTreeInfo::ItemSearchTreesInfo_SearchTreeInfo(datastructures::ShapeTree* p_tree) {
    (java::fr_assign(this->tree, p_tree));
    (java::fr_assign(this->entry_arr, nullptr));
    (java::fr_assign(this->precalculated_tree_shapes, nullptr));
}
}
