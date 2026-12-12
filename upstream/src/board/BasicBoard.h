#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"
#include <vector>

namespace board {
class BasicBoard : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777156LL;
    BasicBoard(geometry::planar::IntBox* p_bounding_box, board::LayerStructure* p_layer_structure, java::Array<geometry::planar::PolylineShape*> p_outline_shapes, int32_t p_outline_cl_class_no, rules::BoardRules* p_rules, board::Communication* p_communication, board::TestLevel* p_test_level);
    virtual board::PolylineTrace* insert_trace_without_cleaning(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state);
    virtual void insert_trace(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state);
    virtual void insert_trace(java::Array<geometry::planar::Point*> p_points, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state);
    virtual board::Via* insert_via(library::Padstack* p_padstack, geometry::planar::Point* p_center, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state, bool p_attach_allowed);
    virtual board::Pin* insert_pin(int32_t p_component_no, int32_t p_pin_no, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state);
    virtual board::ObstacleArea* insert_obstacle(geometry::planar::Area* p_area, int32_t p_layer, int32_t p_clearance_class, board::FixedState* p_fixed_state);
    virtual board::ObstacleArea* insert_obstacle(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_class, int32_t p_component_no, QString p_name, board::FixedState* p_fixed_state);
    virtual board::ViaObstacleArea* insert_via_obstacle(geometry::planar::Area* p_area, int32_t p_layer, int32_t p_clearance_class, board::FixedState* p_fixed_state);
    virtual board::ViaObstacleArea* insert_via_obstacle(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_class, int32_t p_component_no, QString p_name, board::FixedState* p_fixed_state);
    virtual board::ComponentObstacleArea* insert_component_obstacle(geometry::planar::Area* p_area, int32_t p_layer, int32_t p_clearance_class, board::FixedState* p_fixed_state);
    virtual board::ComponentObstacleArea* insert_component_obstacle(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_class, int32_t p_component_no, QString p_name, board::FixedState* p_fixed_state);
    virtual board::ComponentOutline* insert_component_outline(geometry::planar::Area* p_area, bool p_is_front, geometry::planar::Vector* p_translation, double p_rotation_in_degree, int32_t p_component_no, board::FixedState* p_fixed_state);
    virtual board::ConductionArea* insert_conduction_area(geometry::planar::Area* p_area, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, bool p_is_obstacle, board::FixedState* p_fixed_state);
    virtual board::BoardOutline* insert_outline(java::Array<geometry::planar::PolylineShape*> p_outline_shapes, int32_t p_clearance_class_no);
    virtual board::BoardOutline* get_outline();
    virtual void remove_item(board::Item* p_item);
    virtual board::Item* get_item(int32_t p_id_no);
    virtual java::util::Collection<board::Item*>* get_items();
    virtual java::util::Collection<board::Item*>* get_connectable_items(int32_t p_net_no);
    virtual int32_t connectable_item_count(int32_t p_net_no);
    virtual java::util::Collection<board::Item*>* get_component_items(int32_t p_component_no);
    virtual java::util::Collection<board::Pin*>* get_component_pins(int32_t p_component_no);
    virtual board::Pin* get_pin(int32_t p_component_no, int32_t p_pin_no);
    virtual bool remove_items(java::util::Collection<board::Item*>* p_item_list, bool p_with_delete_fixed);
    virtual java::util::Collection<board::ConductionArea*>* get_conduction_areas();
    virtual java::util::Collection<board::Pin*>* get_pins();
    virtual java::util::Collection<board::Pin*>* get_smd_pins();
    virtual java::util::Collection<board::Via*>* get_vias();
    virtual java::util::Collection<board::Trace*>* get_traces();
    virtual double cumulative_trace_length();
    virtual bool combine_traces(int32_t p_net_no);
    virtual bool normalize_traces(int32_t p_net_no);
    virtual bool split_traces(geometry::planar::Point* p_location, int32_t p_layer, int32_t p_net_no);
    virtual java::util::Collection<java::util::Collection<board::Item*>*>* get_connected_sets(int32_t p_net_no);
    virtual java::util::TreeSet<board::SearchTreeObject*>* overlapping_objects(geometry::planar::ConvexShape* p_shape, int32_t p_layer);
    virtual java::util::TreeSet<board::Item*>* overlapping_items_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_clearance_class);
    virtual java::util::TreeSet<board::Item*>* overlapping_items(geometry::planar::Area* p_area, int32_t p_layer);
    virtual bool check_shape(geometry::planar::Area* p_shape, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_class);
    virtual bool check_trace_shape(geometry::planar::TileShape* p_shape, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_class, java::util::TreeSet<board::Pin*>* p_contact_pins);
    virtual bool check_polyline_trace(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_pen_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class);
    virtual int32_t get_layer_count();
    virtual void draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context);
    virtual java::util::TreeSet<board::Item*>* pick_items(geometry::planar::Point* p_location, int32_t p_layer, board::ItemSelectionFilter* p_filter);
    virtual bool contains(geometry::planar::Point* p_point);
    virtual int32_t clearance_value(int32_t p_class_1, int32_t p_class_2, int32_t p_layer);
    virtual int32_t get_max_trace_half_width();
    virtual int32_t get_min_trace_half_width();
    virtual geometry::planar::IntBox* get_bounding_box();
    virtual geometry::planar::IntBox* get_bounding_box(java::util::Collection<board::Item*>* p_item_list);
    virtual void reset_graphics_update_box();
    virtual geometry::planar::IntBox* get_graphics_update_box();
    virtual void join_graphics_update_box(geometry::planar::IntBox* p_box);
    virtual void start_notify_observers();
    virtual void end_notify_observers();
    virtual bool observers_active();
    virtual board::Connectable* make_conductive(board::ObstacleArea* p_area, int32_t p_net_no);
    virtual void insert_item(board::Item* p_item);
    virtual void additional_update_after_change(board::Item* p_item);
    virtual bool undo(java::util::TreeSet<java::lang::Integer*>* p_changed_nets);
    virtual bool redo(java::util::TreeSet<java::lang::Integer*>* p_changed_nets);
    virtual void generate_snapshot();
    virtual bool pop_snapshot();
    // Frees the traces item_list dropped while track_dropped was set, and the search tree
    // shapes and polylines traces gave up meanwhile. The caller must not hold pointers
    // to removed items or replaced polylines.
    void free_dropped_items();
    std::vector<board::ItemSearchTreesInfo*> retired_tree_infos;
    std::vector<geometry::planar::Polyline*> retired_polylines;
    virtual board::Trace* get_trace_tail(geometry::planar::Point* p_location, int32_t p_layer, java::Array<int32_t> p_net_no_arr);
    virtual bool remove_if_cycle(board::Trace* p_trace);
    virtual board::TestLevel* get_test_level();
    virtual void set_test_level(board::TestLevel* p_value);
    virtual void readObject(java::io::ObjectInputStream* p_stream);
    datastructures::UndoableObjects* item_list = nullptr;
    board::Components* components = nullptr;
    rules::BoardRules* rules = nullptr;
    library::BoardLibrary* library = nullptr;
    board::LayerStructure* layer_structure = nullptr;
    board::SearchTreeManager* search_tree_manager = nullptr;
    board::Communication* communication = nullptr;
    geometry::planar::IntBox* bounding_box = nullptr;
    board::TestLevel* test_level = nullptr;
    geometry::planar::IntBox* update_box = nullptr;
    int32_t max_trace_half_width = 0;
    int32_t min_trace_half_width = 0;
    BasicBoard();
    virtual ~BasicBoard() = default;
};
}
