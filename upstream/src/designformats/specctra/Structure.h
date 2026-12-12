#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Structure : public designformats::specctra::ScopeKeyword {
public:
    Structure();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par);
    static void write_default_rules(designformats::specctra::WriteScopeParameter* p_par);
    static void write_via_padstacks(library::BoardLibrary* p_library, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    static void write_control_scope(rules::BoardRules* p_rules, datastructures::IndentFileWriter* p_file);
    static void write_keepout_scope(designformats::specctra::WriteScopeParameter* p_par, board::ObstacleArea* p_keepout);
    static bool read_boundary_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::Structure_BoardConstructionInfo* p_board_construction_info);
    static bool read_layer_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::Structure_BoardConstructionInfo* p_board_construction_info, QString p_string_quote);
    static java::util::Collection<QString>* read_via_padstacks(designformats::specctra::Scanner* p_scanner);
    static bool read_control_scope(designformats::specctra::ReadScopeParameter* p_par);
    static board::AngleRestriction* read_snap_angle(designformats::specctra::Scanner* p_scanner);
    static void write_snap_angle(datastructures::IndentFileWriter* p_file, board::AngleRestriction* p_angle_restriction);
    virtual bool create_board(designformats::specctra::ReadScopeParameter* p_par, designformats::specctra::Structure_BoardConstructionInfo* p_board_construction_info);
    static void insert_missing_power_planes(java::util::Collection<designformats::specctra::Layer*>* p_layer_info, designformats::specctra::NetList* p_netlist, board::BasicBoard* p_board);
    static java::util::Collection<geometry::planar::PolylineShape*>* separate_holes(java::util::Collection<geometry::planar::PolylineShape*>* p_outline_shapes);
    static void update_board_rules(designformats::specctra::ReadScopeParameter* p_par, designformats::specctra::Structure_BoardConstructionInfo* p_board_construction_info, rules::BoardRules* p_board_rules);
    static bool set_clearance_rule(designformats::specctra::Rule_ClearanceRule* p_rule, int32_t p_layer_no, designformats::specctra::CoordinateTransform* p_coordinate_transform, rules::BoardRules* p_board_rules, QString p_string_quote);
    static bool contains_wire_clearance_pair(java::util::Collection<QString>* p_clearance_pairs);
    static void create_default_clearance_classes(rules::BoardRules* p_board_rules);
    static int32_t append_clearance_class(rules::BoardRules* p_board_rules, QString p_name);
    static bool clearance_equals(rules::ClearanceMatrix* p_cl_matrix, int32_t p_layer_1, int32_t p_layer_2);
    static bool insert_keepout(designformats::specctra::Shape_ReadAreaScopeResult* p_area, designformats::specctra::ReadScopeParameter* p_par, designformats::specctra::Structure_KeepoutType* p_keepout_type, board::FixedState* p_fixed_state);
    static void insert_keepout(board::BasicBoard* p_board, geometry::planar::Area* p_area, int32_t p_layer, QString p_clearance_class_name, designformats::specctra::Structure_KeepoutType* p_keepout_type, board::FixedState* p_fixed_state);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~Structure() = default;
};
class Structure_KeepoutType : public java::lang::Enum {
public:
    static designformats::specctra::Structure_KeepoutType* keepout;
    static designformats::specctra::Structure_KeepoutType* via_keepout;
    static designformats::specctra::Structure_KeepoutType* place_keepout;
    static java::Array<designformats::specctra::Structure_KeepoutType*> values();
    Structure_KeepoutType(QString p_name, int32_t p_ord = 0);
    virtual ~Structure_KeepoutType() = default;
};
class Structure_BoardConstructionInfo : public virtual java::lang::Object {
public:
    java::util::Collection<designformats::specctra::Layer*>* layer_info = nullptr;
    designformats::specctra::Shape* bounding_shape = nullptr;
    java::util::LinkedList<designformats::specctra::Shape*>* outline_shapes = nullptr;
    QString outline_clearance_class_name{};
    int32_t found_layer_count = 0;
    java::util::Collection<designformats::specctra::Rule*>* default_rules = nullptr;
    java::util::Collection<designformats::specctra::Structure_LayerRule*>* layer_dependent_rules = nullptr;
    Structure_BoardConstructionInfo();
    virtual ~Structure_BoardConstructionInfo() = default;
};
class Structure_LayerRule : public virtual java::lang::Object {
public:
    Structure_LayerRule(QString p_layer_name, java::util::Collection<designformats::specctra::Rule*>* p_rule);
    QString layer_name{};
    java::util::Collection<designformats::specctra::Rule*>* rule = nullptr;
    Structure_LayerRule() = default;
    virtual ~Structure_LayerRule() = default;
};
class Structure_OutlineShape : public virtual java::lang::Object {
public:
    Structure_OutlineShape(geometry::planar::PolylineShape* p_shape);
    virtual bool contains_all_corners(designformats::specctra::Structure_OutlineShape* p_other_shape);
    geometry::planar::PolylineShape* shape = nullptr;
    geometry::planar::IntBox* bounding_box = nullptr;
    java::Array<geometry::planar::TileShape*> convex_shapes{};
    bool is_hole = false;
    Structure_OutlineShape() = default;
    virtual ~Structure_OutlineShape() = default;
};
}}
