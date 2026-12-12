#include "designformats/specctra/Circle.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/IntPoint.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Circle.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace designformats { namespace specctra {
Circle::Circle(designformats::specctra::Layer* p_layer, java::Array<double> p_coor) : designformats::specctra::Shape(p_layer) {
    (java::fr_assign(this->coor, p_coor));
}

Circle::Circle(designformats::specctra::Layer* p_layer, double p_radius, double p_center_x, double p_center_y) : designformats::specctra::Shape(p_layer) {
    (java::fr_assign(this->coor, java::Array<double>(3)));
    (java::fr_assign(this->coor[0], p_radius));
    (java::fr_assign(this->coor[1], p_center_x));
    (java::fr_assign(this->coor[2], p_center_y));
}

geometry::planar::Shape* Circle::transform_to_board(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::Array<double> location = java::Array<double>(2);
    (java::fr_assign(location[0], this->coor[1]));
    (java::fr_assign(location[1], this->coor[2]));
    geometry::planar::IntPoint* center = java::narrow<geometry::planar::IntPoint*>(p_coordinate_transform->dsn_to_board(location)->round());
    int32_t radius = java::fr_num(static_cast<int32_t>(java::lang::Math::round((p_coordinate_transform->dsn_to_board(this->coor[0]) / 2))));
    return java::narrow<geometry::planar::Shape*>(new geometry::planar::Circle(center, radius));
}

geometry::planar::Shape* Circle::transform_to_board_rel(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::Array<int32_t> new_coor = java::Array<int32_t>(3);
    (java::fr_assign(new_coor[0], static_cast<int32_t>(java::lang::Math::round((p_coordinate_transform->dsn_to_board(this->coor[0]) / 2)))));
    for (int32_t i = 1; (java::fr_cmp(i, 3) < 0); ++i) {
        (java::fr_assign(new_coor[i], static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board(this->coor[i])))));
    }
    return java::narrow<geometry::planar::Shape*>(new geometry::planar::Circle(new geometry::planar::IntPoint(new_coor[1], new_coor[2]), new_coor[0]));
}

designformats::specctra::Rectangle* Circle::bounding_box() {
    java::Array<double> bounds = java::Array<double>(4);
    (java::fr_assign(bounds[0], (this->coor[1] - this->coor[0])));
    (java::fr_assign(bounds[1], (this->coor[2] - this->coor[0])));
    (java::fr_assign(bounds[2], (this->coor[1] + this->coor[0])));
    (java::fr_assign(bounds[3], (this->coor[2] + this->coor[0])));
    return java::narrow<designformats::specctra::Rectangle*>(new designformats::specctra::Rectangle(layer, bounds));
}

void Circle::write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x63\x69\x72\x63\x6c\x65\x20", 8));
    p_identifier_type->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    for (int32_t i = 0; (java::fr_cmp(i, coor.length) < 0); ++i) {
        p_file->write(QString::fromUtf8("\x20", 1));
        p_file->write(java::lang::Double::toString(this->coor[i]));
    }
    p_file->write(QString::fromUtf8("\x29", 1));
}

void Circle::write_scope_int(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x63\x69\x72\x63\x6c\x65\x20", 8));
    p_identifier_type->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    for (int32_t i = 0; (java::fr_cmp(i, coor.length) < 0); ++i) {
        p_file->write(QString::fromUtf8("\x20", 1));
        java::lang::Integer* curr_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(this->coor[i]))));
        p_file->write(curr_coor->toString());
    }
    p_file->write(QString::fromUtf8("\x29", 1));
}
}}
