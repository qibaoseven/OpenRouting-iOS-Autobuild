#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class ItemSearchTreesInfo : public virtual java::lang::Object {
public:
    ItemSearchTreesInfo();
    virtual java::Array<datastructures::ShapeTree_Leaf*> get_tree_entries(datastructures::ShapeTree* p_tree);
    virtual void set_tree_entries(java::Array<datastructures::ShapeTree_Leaf*> p_tree_entries, datastructures::ShapeTree* p_tree);
    virtual java::Array<geometry::planar::TileShape*> get_precalculated_tree_shapes(datastructures::ShapeTree* p_tree);
    virtual void set_precalculated_tree_shapes(java::Array<geometry::planar::TileShape*> p_tile_shapes, datastructures::ShapeTree* p_tree);
    virtual void clear_precalculated_tree_shapes();
    java::util::Collection<board::ItemSearchTreesInfo_SearchTreeInfo*>* tree_list = nullptr;
    virtual ~ItemSearchTreesInfo() = default;
};
class ItemSearchTreesInfo_SearchTreeInfo : public virtual java::lang::Object {
public:
    ItemSearchTreesInfo_SearchTreeInfo(datastructures::ShapeTree* p_tree);
    datastructures::ShapeTree* tree = nullptr;
    java::Array<datastructures::ShapeTree_Leaf*> entry_arr{};
    java::Array<geometry::planar::TileShape*> precalculated_tree_shapes{};
    ItemSearchTreesInfo_SearchTreeInfo() = default;
    virtual ~ItemSearchTreesInfo_SearchTreeInfo() = default;
};
}
