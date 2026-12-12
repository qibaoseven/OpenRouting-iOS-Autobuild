#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
#include "board/SearchTreeObject.h"
#include "boardgraphics/Drawable.h"
#include "datastructures/UndoableObjects.h"
namespace board {
class Item : public virtual java::lang::Object, public virtual boardgraphics::Drawable, public virtual board::SearchTreeObject, public virtual board::ObjectInfoPanel_Printable, public virtual datastructures::UndoableObjects_Storable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777237LL;
    virtual int32_t compareTo(java::lang::Object* p_other);
    virtual int32_t get_id_no();
    virtual bool contains_net(int32_t p_net_no);
    virtual bool is_obstacle(int32_t p_net_no);
    virtual bool is_trace_obstacle(int32_t p_net_no);
    virtual bool is_obstacle(board::Item* p_other) = 0;
    virtual bool shares_net(board::Item* p_other);
    virtual bool shares_net_no(java::Array<int32_t> p_net_no_arr);
    virtual int32_t tile_shape_count() = 0;
    virtual geometry::planar::TileShape* get_tile_shape(int32_t p_index);
    virtual int32_t tree_shape_count(datastructures::ShapeTree* p_tree);
    virtual geometry::planar::TileShape* get_tree_shape(datastructures::ShapeTree* p_tree, int32_t p_index);
    virtual java::Array<geometry::planar::TileShape*> get_precalculated_tree_shapes(datastructures::ShapeTree* p_tree);
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::ShapeSearchTree* p_search_tree) = 0;
    virtual bool is_on_the_board();
    virtual void set_on_the_board(bool p_value);
    virtual board::Item* copy(int32_t p_id_no) = 0;
    virtual java::lang::Object* clone();
    virtual bool is_on_layer(int32_t p_layer) = 0;
    virtual int32_t first_layer() = 0;
    virtual int32_t last_layer() = 0;
    virtual bool write(java::io::ObjectOutputStream* p_stream) = 0;
    virtual void translate_by(geometry::planar::Vector* p_vector) = 0;
    virtual void turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) = 0;
    virtual void rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole) = 0;
    virtual void change_placement_side(geometry::planar::IntPoint* p_pole) = 0;
    virtual geometry::planar::IntBox* bounding_box() = 0;
    virtual void move_by(geometry::planar::Vector* p_vector);
    virtual bool shares_layer(board::Item* p_other);
    virtual int32_t first_common_layer(board::Item* p_other);
    virtual int32_t last_common_layer(board::Item* p_other);
    virtual QString component_name();
    virtual int32_t clearance_violation_count();
    virtual java::util::Collection<board::ClearanceViolation*>* clearance_violations();
    virtual java::util::TreeSet<board::Item*>* get_all_contacts();
    virtual java::util::TreeSet<board::Item*>* get_all_contacts(int32_t p_layer);
    virtual bool is_connected();
    virtual bool is_connected_on_layer(int32_t p_layer);
    virtual java::util::TreeSet<board::Item*>* get_normal_contacts();
    virtual geometry::planar::Point* normal_contact_point(board::Item* p_other);
    virtual geometry::planar::Point* normal_contact_point(board::Trace* p_other);
    virtual geometry::planar::Point* normal_contact_point(board::DrillItem* p_other);
    virtual java::util::TreeSet<board::Item*>* get_connected_set(int32_t p_net_no);
    virtual java::util::TreeSet<board::Item*>* get_connected_set(int32_t p_net_no, bool p_stop_at_plane);
    virtual void get_connected_set_recu(java::util::TreeSet<board::Item*>* p_result, int32_t p_net_no, bool p_stop_at_plane);
    virtual bool is_overlap();
    virtual bool is_cycle_recu(java::util::TreeSet<board::Item*>* p_visited_items, board::Item* p_search_item, board::Item* p_come_from_item, bool p_ignore_areas);
    virtual java::util::TreeSet<board::Item*>* get_unconnected_set(int32_t p_net_no);
    virtual java::util::TreeSet<board::Item*>* get_connection_items();
    virtual java::util::TreeSet<board::Item*>* get_connection_items(board::Item_StopConnectionOption* p_stop_option);
    virtual bool is_tail();
    virtual java::Array<geometry::planar::Point*> get_ratsnest_corners();
    using boardgraphics::Drawable::draw;
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity) = 0;
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::awt::Color p_color, double p_intensity);
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context);
    virtual bool validate();
    virtual int32_t shape_layer(int32_t p_index) = 0;
    Item(java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_component_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual bool is_user_fixed();
    virtual bool is_delete_fixed();
    virtual bool is_shove_fixed();
    virtual board::FixedState* get_fixed_state();
    virtual bool is_drillable(int32_t p_net_no);
    virtual void set_fixed_state(board::FixedState* p_fixed_state);
    virtual void unfix();
    virtual bool is_route();
    virtual bool is_connectable();
    virtual int32_t net_count();
    virtual int32_t get_net_no(int32_t p_no);
    virtual int32_t get_component_no();
    virtual bool remove_from_net(int32_t p_net_no);
    virtual int32_t clearance_class_no();
    virtual void set_clearance_class_no(int32_t p_index);
    virtual void change_clearance_class(int32_t p_index);
    virtual void assign_component_no(int32_t p_no);
    virtual void assign_net_no(int32_t p_net_no);
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter) = 0;
    virtual bool is_selected_by_fixed_filter(board::ItemSelectionFilter* p_filter);
    virtual void set_search_tree_entries(java::Array<datastructures::ShapeTree_Leaf*> p_tree_entries, datastructures::ShapeTree* p_tree);
    virtual java::Array<datastructures::ShapeTree_Leaf*> get_search_tree_entries(board::ShapeSearchTree* p_tree);
    virtual void set_precalculated_tree_shapes(java::Array<geometry::planar::TileShape*> p_shapes, board::ShapeSearchTree* p_tree);
    virtual void clear_search_tree_entries();
    virtual void clear_derived_data();
    virtual void print_net_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual void print_clearance_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual void print_fixed_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual void print_contact_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual void print_clearance_violation_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual void print_connectable_item_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual void print_item_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual bool nets_normal();
    virtual bool nets_equal(board::Item* p_other);
    virtual bool nets_equal(java::Array<int32_t> p_net_no_arr);
    virtual bool is_fanout_via(java::util::TreeSet<board::Item*>* p_ignore_items);
    int32_t clearance_class = 0;
    board::BasicBoard* board = nullptr;
    java::Array<int32_t> net_no_arr{};
    board::ItemSearchTreesInfo* search_trees_info = nullptr;
    board::FixedState* fixed_state = nullptr;
    int32_t component_no = 0;
    int32_t id_no = 0;
    bool on_the_board = false;
    static double PROTECT_FANOUT_LENGTH;
    using board::SearchTreeObject::shape_layer;
    using board::SearchTreeObject::is_trace_obstacle;
    using board::SearchTreeObject::is_obstacle;
    Item();
    virtual ~Item() = default;
};
class Item_StopConnectionOption : public java::lang::Enum {
public:
    static board::Item_StopConnectionOption* NONE;
    static board::Item_StopConnectionOption* FANOUT_VIA;
    static board::Item_StopConnectionOption* VIA;
    static java::Array<board::Item_StopConnectionOption*> values();
    Item_StopConnectionOption(QString p_name, int32_t p_ord = 0);
    virtual ~Item_StopConnectionOption() = default;
};
}
