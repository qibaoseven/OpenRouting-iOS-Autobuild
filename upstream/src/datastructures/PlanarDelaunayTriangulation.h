#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class PlanarDelaunayTriangulation : public virtual java::lang::Object {
public:
    PlanarDelaunayTriangulation(java::util::Collection<datastructures::PlanarDelaunayTriangulation_Storable*>* p_object_list);
    virtual java::util::Collection<datastructures::PlanarDelaunayTriangulation_ResultEdge*>* get_edge_lines();
    virtual bool split(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle, datastructures::PlanarDelaunayTriangulation_Corner* p_corner);
    virtual bool legalize_edge(datastructures::PlanarDelaunayTriangulation_Corner* p_corner, datastructures::PlanarDelaunayTriangulation_Edge* p_edge);
    virtual bool validate();
    virtual int32_t new_edge_id_no();
    datastructures::PlanarDelaunayTriangulation_TriangleGraph* search_graph = nullptr;
    java::util::Collection<datastructures::PlanarDelaunayTriangulation_Edge*>* degenerate_edges = nullptr;
    int32_t last_edge_id_no = 0;
    static int32_t seed;
    static java::util::Random* random_generator;
    PlanarDelaunayTriangulation();
    virtual ~PlanarDelaunayTriangulation() = default;
};
class PlanarDelaunayTriangulation_Storable : public virtual java::lang::Object {
public:
    virtual java::Array<geometry::planar::Point*> get_triangulation_corners() = 0;
    virtual ~PlanarDelaunayTriangulation_Storable() = default;
};
class PlanarDelaunayTriangulation_ResultEdge : public virtual java::lang::Object {
public:
    PlanarDelaunayTriangulation_ResultEdge(geometry::planar::Point* p_start_point, datastructures::PlanarDelaunayTriangulation_Storable* p_start_object, geometry::planar::Point* p_end_point, datastructures::PlanarDelaunayTriangulation_Storable* p_end_object);
    geometry::planar::Point* start_point = nullptr;
    datastructures::PlanarDelaunayTriangulation_Storable* start_object = nullptr;
    geometry::planar::Point* end_point = nullptr;
    datastructures::PlanarDelaunayTriangulation_Storable* end_object = nullptr;
    PlanarDelaunayTriangulation_ResultEdge() = default;
    virtual ~PlanarDelaunayTriangulation_ResultEdge() = default;
};
class PlanarDelaunayTriangulation_Corner : public virtual java::lang::Object {
public:
    PlanarDelaunayTriangulation_Corner(datastructures::PlanarDelaunayTriangulation_Storable* p_object, geometry::planar::Point* p_coor);
    virtual geometry::planar::Side* side_of(datastructures::PlanarDelaunayTriangulation_Corner* p_1, datastructures::PlanarDelaunayTriangulation_Corner* p_2);
    datastructures::PlanarDelaunayTriangulation_Storable* object = nullptr;
    geometry::planar::Point* coor = nullptr;
    PlanarDelaunayTriangulation_Corner() = default;
    virtual ~PlanarDelaunayTriangulation_Corner() = default;
};
class PlanarDelaunayTriangulation_Edge : public virtual java::lang::Object {
public:
    datastructures::PlanarDelaunayTriangulation* this$0 = nullptr;
    PlanarDelaunayTriangulation_Edge(datastructures::PlanarDelaunayTriangulation* p_this$0, datastructures::PlanarDelaunayTriangulation_Corner* p_start_corner, datastructures::PlanarDelaunayTriangulation_Corner* p_end_corner);
    virtual int32_t compareTo(datastructures::PlanarDelaunayTriangulation_Edge* p_other);
    virtual void set_left_triangle(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle);
    virtual datastructures::PlanarDelaunayTriangulation_Triangle* get_left_triangle();
    virtual void set_right_triangle(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle);
    virtual datastructures::PlanarDelaunayTriangulation_Triangle* get_right_triangle();
    virtual datastructures::PlanarDelaunayTriangulation_Corner* common_corner(datastructures::PlanarDelaunayTriangulation_Edge* p_other);
    virtual datastructures::PlanarDelaunayTriangulation_Triangle* other_neighbour(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle);
    virtual bool is_legal();
    virtual datastructures::PlanarDelaunayTriangulation_Edge* flip();
    virtual bool validate();
    datastructures::PlanarDelaunayTriangulation_Corner* start_corner = nullptr;
    datastructures::PlanarDelaunayTriangulation_Corner* end_corner = nullptr;
    datastructures::PlanarDelaunayTriangulation_Triangle* left_triangle = nullptr;
    datastructures::PlanarDelaunayTriangulation_Triangle* right_triangle = nullptr;
    int32_t id_no = 0;
    PlanarDelaunayTriangulation_Edge();
    virtual ~PlanarDelaunayTriangulation_Edge() = default;
};
class PlanarDelaunayTriangulation_Triangle : public virtual java::lang::Object {
public:
    datastructures::PlanarDelaunayTriangulation* this$0 = nullptr;
    PlanarDelaunayTriangulation_Triangle(datastructures::PlanarDelaunayTriangulation* p_this$0, java::Array<datastructures::PlanarDelaunayTriangulation_Edge*> p_edge_lines, datastructures::PlanarDelaunayTriangulation_Triangle* p_first_parent);
    virtual bool is_leaf();
    virtual datastructures::PlanarDelaunayTriangulation_Corner* get_corner(int32_t p_no);
    virtual datastructures::PlanarDelaunayTriangulation_Corner* opposite_corner(datastructures::PlanarDelaunayTriangulation_Edge* p_edge_line);
    virtual bool contains(datastructures::PlanarDelaunayTriangulation_Corner* p_corner);
    virtual void get_leaf_edges(java::util::TreeSet<datastructures::PlanarDelaunayTriangulation_Edge*>* p_result_edges);
    virtual java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*> split_at_inner_point(datastructures::PlanarDelaunayTriangulation_Corner* p_corner);
    virtual java::Array<datastructures::PlanarDelaunayTriangulation_Triangle*> split_at_border_point(datastructures::PlanarDelaunayTriangulation_Corner* p_corner, datastructures::PlanarDelaunayTriangulation_Triangle* p_neighbour_to_split);
    virtual bool validate();
    virtual void initialize_is_on_the_left_of_edge_line_array();
    java::Array<datastructures::PlanarDelaunayTriangulation_Edge*> edge_lines{};
    java::Array<int8_t> is_on_the_left_of_edge_line{};
    java::util::Collection<datastructures::PlanarDelaunayTriangulation_Triangle*>* children = nullptr;
    datastructures::PlanarDelaunayTriangulation_Triangle* first_parent = nullptr;
    PlanarDelaunayTriangulation_Triangle();
    virtual ~PlanarDelaunayTriangulation_Triangle() = default;
};
class PlanarDelaunayTriangulation_TriangleGraph : public virtual java::lang::Object {
public:
    PlanarDelaunayTriangulation_TriangleGraph(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle);
    virtual void insert(datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle, datastructures::PlanarDelaunayTriangulation_Triangle* p_parent);
    virtual datastructures::PlanarDelaunayTriangulation_Triangle* position_locate(datastructures::PlanarDelaunayTriangulation_Corner* p_corner);
    virtual datastructures::PlanarDelaunayTriangulation_Triangle* position_locate_reku(datastructures::PlanarDelaunayTriangulation_Corner* p_corner, datastructures::PlanarDelaunayTriangulation_Triangle* p_triangle);
    datastructures::PlanarDelaunayTriangulation_Triangle* anchor = nullptr;
    PlanarDelaunayTriangulation_TriangleGraph();
    virtual ~PlanarDelaunayTriangulation_TriangleGraph() = default;
};
}
