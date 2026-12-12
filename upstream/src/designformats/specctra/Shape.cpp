#include "designformats/specctra/Shape.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/PolylineShape.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/PolylineArea.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/PolylineShape.h"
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
Shape::Shape(designformats::specctra::Layer* p_layer) {
    (java::fr_assign(this->layer, p_layer));
}

designformats::specctra::Shape* Shape::read_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure) {
    designformats::specctra::Shape* result = nullptr;
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
        (java::fr_assign(next_token, p_scanner->next_token()));
    }
    if (java::fr_eq(next_token, designformats::specctra::Keyword::RECTANGLE)) {
        (java::fr_assign(result, designformats::specctra::Shape::read_rectangle_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure))));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::POLYGON)) {
        (java::fr_assign(result, designformats::specctra::Shape::read_polygon_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure))));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::CIRCLE)) {
        (java::fr_assign(result, designformats::specctra::Shape::read_circle_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure))));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::POLYGON_PATH)) {
        (java::fr_assign(result, designformats::specctra::Shape::read_polygon_path_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure))));
    } else {
        designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
    }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 40));
    java::lang::System::out.println(e);
    return java::narrow<designformats::specctra::Shape*>(result);
    }
    return java::narrow<designformats::specctra::Shape*>(result);
}

designformats::specctra::PolylinePath* Shape::read_polyline_path_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure) {
    try {
    designformats::specctra::Layer* layer = nullptr;
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::fr_eq(next_token, designformats::specctra::Keyword::PCB_SCOPE)) {
        (java::fr_assign(layer, designformats::specctra::Layer::PCB));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::SIGNAL)) {
        (java::fr_assign(layer, designformats::specctra::Layer::SIGNAL));
    } else {
        if (java::fr_eq(p_layer_structure, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x50\x61\x74\x68\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6f\x6e\x6c\x79\x20\x6c\x61\x79\x65\x72\x20\x74\x79\x70\x65\x73\x20\x70\x63\x62\x20\x6f\x72\x20\x73\x69\x67\x6e\x61\x6c\x20\x65\x78\x70\x65\x63\x74\x65\x64", 64));
            return nullptr;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x50\x61\x74\x68\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 51));
            return nullptr;
        }
        int32_t layer_no = java::fr_num(p_layer_structure->get_no(java::as_string(next_token)));
        if (((java::fr_cmp(layer_no, 0) < 0) || (java::fr_cmp(layer_no, p_layer_structure->arr.length) >= 0))) {
            java::lang::System::out.print(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x6c\x69\x6e\x65\x5f\x70\x61\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65\x20", 43));
            java::lang::System::out.print(java::as_string(next_token));
            java::lang::System::out.println(QString::fromUtf8("\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64\x20\x69\x6e\x20\x6c\x61\x79\x65\x72\x20\x73\x74\x72\x75\x63\x74\x75\x72\x65\x20", 30));
            return nullptr;
        }
        (java::fr_assign(layer, p_layer_structure->arr[layer_no]));
    }
    java::util::Collection<java::lang::Object*>* corner_list = java::narrow<java::util::Collection<java::lang::Object*>*>(new java::util::LinkedList<java::lang::Object*>());
    for (; ; ) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        corner_list->add(next_token);
    }
    if ((java::fr_cmp(corner_list->size(), 5) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x50\x61\x74\x68\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x74\x6f\x20\x66\x65\x77\x20\x6e\x75\x6d\x62\x65\x72\x73\x20\x69\x6e\x20\x73\x63\x6f\x70\x65", 48));
        return nullptr;
    }
    java::util::Iterator<java::lang::Object*>* it = java::narrow<java::util::Iterator<java::lang::Object*>*>(corner_list->iterator());
    double width = java::fr_num(0);
    java::lang::Object* next_object = java::narrow<java::lang::Object*>(java::narrow<java::lang::Object*>(it->next()));
    if ((java::narrow<java::lang::Double*>(next_object) != nullptr)) {
        (java::fr_assign(width, java::narrow<java::lang::Double*>(next_object)->doubleValue()));
    } else     if ((java::narrow<java::lang::Integer*>(next_object) != nullptr)) {
        (java::fr_assign(width, java::narrow<java::lang::Integer*>(next_object)->intValue()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x50\x61\x74\x68\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 40));
        return nullptr;
    }
    java::Array<double> corner_arr = java::Array<double>((corner_list->size() - 1));
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(next_object, java::narrow<java::lang::Object*>(it->next())));
        if ((java::narrow<java::lang::Double*>(next_object) != nullptr)) {
            (java::fr_assign(corner_arr[i], java::narrow<java::lang::Double*>(next_object)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_object) != nullptr)) {
            (java::fr_assign(corner_arr[i], java::narrow<java::lang::Integer*>(next_object)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x70\x61\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
            return nullptr;
        }
    }
    return java::narrow<designformats::specctra::PolylinePath*>(new designformats::specctra::PolylinePath(layer, width, corner_arr));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x50\x61\x74\x68\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 47));
    java::lang::System::out.println(e);
    return nullptr;
    }
}

designformats::specctra::Shape_ReadAreaScopeResult* Shape::read_area_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure, bool p_skip_window_scopes) {
    java::util::Collection<designformats::specctra::Shape*>* shape_list = java::narrow<java::util::Collection<designformats::specctra::Shape*>*>(new java::util::LinkedList<designformats::specctra::Shape*>());
    QString clearance_class_name = nullptr;
    QString area_name = nullptr;
    bool result_ok = java::fr_num(true);
    java::lang::Object* next_token = nullptr;
    try {
    (java::fr_assign(next_token, p_scanner->next_token()));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x61\x72\x65\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 45));
    return nullptr;
    }
    if (java::is_string(next_token)) {
        QString curr_name = java::as_string(next_token);
        if (!curr_name.isEmpty()) {
            (java::fr_assign(area_name, curr_name));
        }
    }
    designformats::specctra::Shape* curr_shape = java::narrow<designformats::specctra::Shape*>(designformats::specctra::Shape::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure)));
    if (java::fr_eq(curr_shape, nullptr)) {
        (java::fr_assign(result_ok, false));
    }
    shape_list->add(curr_shape);
    (java::fr_assign(next_token, nullptr));
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x61\x72\x65\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 45));
        return nullptr;
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x61\x72\x65\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 45));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if ((java::fr_eq(next_token, designformats::specctra::Keyword::WINDOW) && !p_skip_window_scopes)) {
                designformats::specctra::Shape* hole_shape = java::narrow<designformats::specctra::Shape*>(designformats::specctra::Shape::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure)));
                shape_list->add(hole_shape);
                try {
                (java::fr_assign(next_token, p_scanner->next_token()));
                } catch (java::io::IOException* e) {
                java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x61\x72\x65\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 45));
                return nullptr;
                }
                if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
                    java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x61\x72\x65\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x65\x64\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
                    return nullptr;
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CLEARANCE_CLASS)) {
                (java::fr_assign(clearance_class_name, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
        }
    }
    if (!result_ok) {
        return nullptr;
    }
    return java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(new designformats::specctra::Shape_ReadAreaScopeResult(area_name, shape_list, clearance_class_name));
}

designformats::specctra::Rectangle* Shape::read_rectangle_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure) {
    try {
    designformats::specctra::Layer* rect_layer = nullptr;
    java::Array<double> rect_coor = java::Array<double>(4);
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::fr_eq(next_token, designformats::specctra::Keyword::PCB_SCOPE)) {
        (java::fr_assign(rect_layer, designformats::specctra::Layer::PCB));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::SIGNAL)) {
        (java::fr_assign(rect_layer, designformats::specctra::Layer::SIGNAL));
    } else     if ((!java::fr_eq(p_layer_structure, nullptr))) {
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x72\x65\x63\x74\x61\x6e\x67\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 54));
            return nullptr;
        }
        QString layer_name = java::as_string(next_token);
        int32_t layer_no = java::fr_num(p_layer_structure->get_no(layer_name));
        if (((java::fr_cmp(layer_no, 0) < 0) || (java::fr_cmp(layer_no, p_layer_structure->arr.length) >= 0))) {
            java::lang::System::out.println(((QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x72\x65\x63\x74\x61\x6e\x67\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65\x20", 39) + layer_name) + QString::fromUtf8("\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64\x20\x69\x6e\x20\x6c\x61\x79\x65\x72\x20\x73\x74\x72\x75\x63\x74\x75\x72\x65\x20", 30)));
        } else {
            (java::fr_assign(rect_layer, p_layer_structure->arr[layer_no]));
        }
    } else {
        (java::fr_assign(rect_layer, designformats::specctra::Layer::SIGNAL));
    }
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
            (java::fr_assign(rect_coor[i], java::narrow<java::lang::Double*>(next_token)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            (java::fr_assign(rect_coor[i], java::narrow<java::lang::Integer*>(next_token)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x72\x65\x63\x74\x61\x6e\x67\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
            return nullptr;
        }
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x72\x65\x63\x74\x61\x6e\x67\x6c\x65\x5f\x73\x63\x6f\x70\x65\x20\x29\x20\x65\x78\x70\x65\x63\x74\x65\x64", 37));
        return nullptr;
    }
    if (java::fr_eq(rect_layer, nullptr)) {
        return nullptr;
    }
    return java::narrow<designformats::specctra::Rectangle*>(new designformats::specctra::Rectangle(rect_layer, rect_coor));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x72\x65\x63\x74\x61\x6e\x67\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 50));
    java::lang::System::out.println(e);
    return nullptr;
    }
}

designformats::specctra::Polygon* Shape::read_polygon_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure) {
    try {
    designformats::specctra::Layer* polygon_layer = nullptr;
    bool layer_ok = java::fr_num(true);
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::fr_eq(next_token, designformats::specctra::Keyword::PCB_SCOPE)) {
        (java::fr_assign(polygon_layer, designformats::specctra::Layer::PCB));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::SIGNAL)) {
        (java::fr_assign(polygon_layer, designformats::specctra::Layer::SIGNAL));
    } else {
        if (java::fr_eq(p_layer_structure, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6f\x6e\x6c\x79\x20\x6c\x61\x79\x65\x72\x20\x74\x79\x70\x65\x73\x20\x70\x63\x62\x20\x6f\x72\x20\x73\x69\x67\x6e\x61\x6c\x20\x65\x78\x70\x65\x63\x74\x65\x64", 65));
            return nullptr;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 52));
            return nullptr;
        }
        int32_t layer_no = java::fr_num(p_layer_structure->get_no(java::as_string(next_token)));
        if (((java::fr_cmp(layer_no, 0) < 0) || (java::fr_cmp(layer_no, p_layer_structure->arr.length) >= 0))) {
            java::lang::System::out.print(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65\x20", 37));
            java::lang::System::out.print(java::as_string(next_token));
            java::lang::System::out.println(QString::fromUtf8("\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64\x20\x69\x6e\x20\x6c\x61\x79\x65\x72\x20\x73\x74\x72\x75\x63\x74\x75\x72\x65\x20", 30));
            (java::fr_assign(layer_ok, false));
        } else {
            (java::fr_assign(polygon_layer, p_layer_structure->arr[layer_no]));
        }
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    java::util::Collection<java::lang::Object*>* coor_list = java::narrow<java::util::Collection<java::lang::Object*>*>(new java::util::LinkedList<java::lang::Object*>());
    for (; ; ) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 48));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            (java::fr_assign(next_token, p_scanner->next_token()));
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        coor_list->add(next_token);
    }
    if (!layer_ok) {
        return nullptr;
    }
    java::Array<double> coor_arr = java::Array<double>(coor_list->size());
    java::util::Iterator<java::lang::Object*>* it = java::narrow<java::util::Iterator<java::lang::Object*>*>(coor_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, coor_arr.length) < 0); ++i) {
        java::lang::Object* next_object = java::narrow<java::lang::Object*>(java::narrow<java::lang::Object*>(it->next()));
        if ((java::narrow<java::lang::Double*>(next_object) != nullptr)) {
            (java::fr_assign(coor_arr[i], java::narrow<java::lang::Double*>(next_object)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_object) != nullptr)) {
            (java::fr_assign(coor_arr[i], java::narrow<java::lang::Integer*>(next_object)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 41));
            return nullptr;
        }
    }
    return java::narrow<designformats::specctra::Polygon*>(new designformats::specctra::Polygon(polygon_layer, coor_arr));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x65\x63\x74\x61\x6e\x67\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 44));
    java::lang::System::out.println(e);
    return nullptr;
    }
}

designformats::specctra::Circle* Shape::read_circle_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure) {
    try {
    designformats::specctra::Layer* circle_layer = nullptr;
    bool layer_ok = java::fr_num(true);
    java::Array<double> circle_coor = java::Array<double>(3);
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::fr_eq(next_token, designformats::specctra::Keyword::PCB_SCOPE)) {
        (java::fr_assign(circle_layer, designformats::specctra::Layer::PCB));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::SIGNAL)) {
        (java::fr_assign(circle_layer, designformats::specctra::Layer::SIGNAL));
    } else {
        if (java::fr_eq(p_layer_structure, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x63\x69\x72\x63\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x70\x5f\x6c\x61\x79\x65\x72\x5f\x73\x74\x72\x75\x63\x74\x75\x72\x65\x20\x21\x3d\x20\x6e\x75\x6c\x6c\x20\x65\x78\x70\x65\x63\x74\x65\x64", 59));
            return nullptr;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x63\x69\x72\x63\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x66\x6f\x72\x20\x6c\x61\x79\x65\x72\x5f\x6e\x61\x6d\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 55));
            return nullptr;
        }
        int32_t layer_no = java::fr_num(p_layer_structure->get_no(java::as_string(next_token)));
        if (((java::fr_cmp(layer_no, 0) < 0) || (java::fr_cmp(layer_no, p_layer_structure->arr.length) >= 0))) {
            java::lang::System::out.print(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x63\x69\x72\x63\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x77\x69\x74\x68\x20\x6e\x61\x6d\x65\x20", 41));
            java::lang::System::out.print(java::as_string(next_token));
            java::lang::System::out.println(QString::fromUtf8("\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64\x20\x69\x6e\x20\x6c\x61\x79\x65\x72\x20\x73\x74\x72\x75\x63\x74\x75\x72\x65\x20", 30));
            (java::fr_assign(layer_ok, false));
        } else {
            (java::fr_assign(circle_layer, p_layer_structure->arr[layer_no]));
        }
    }
    int32_t curr_index = java::fr_num(0);
    for (; ; ) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if ((java::fr_cmp(curr_index, 2) > 0)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x63\x69\x72\x63\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x65\x64\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 48));
            return nullptr;
        }
        if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
            (java::fr_assign(circle_coor[curr_index], java::narrow<java::lang::Double*>(next_token)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            (java::fr_assign(circle_coor[curr_index], java::narrow<java::lang::Integer*>(next_token)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x63\x69\x72\x63\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 40));
            return nullptr;
        }
        ++curr_index;
    }
    if (!layer_ok) {
        return nullptr;
    }
    return java::narrow<designformats::specctra::Circle*>(new designformats::specctra::Circle(circle_layer, circle_coor));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x72\x65\x63\x74\x61\x6e\x67\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 50));
    java::lang::System::out.println(e);
    return nullptr;
    }
}

designformats::specctra::PolygonPath* Shape::read_polygon_path_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure) {
    try {
    designformats::specctra::Layer* layer = nullptr;
    bool layer_ok = java::fr_num(true);
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::fr_eq(next_token, designformats::specctra::Keyword::PCB_SCOPE)) {
        (java::fr_assign(layer, designformats::specctra::Layer::PCB));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::SIGNAL)) {
        (java::fr_assign(layer, designformats::specctra::Layer::SIGNAL));
    } else {
        if (java::fr_eq(p_layer_structure, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x70\x61\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6f\x6e\x6c\x79\x20\x6c\x61\x79\x65\x72\x20\x74\x79\x70\x65\x73\x20\x70\x63\x62\x20\x6f\x72\x20\x73\x69\x67\x6e\x61\x6c\x20\x65\x78\x70\x65\x63\x74\x65\x64", 70));
            return nullptr;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x61\x74\x68\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
            return nullptr;
        }
        int32_t layer_no = java::fr_num(p_layer_structure->get_no(java::as_string(next_token)));
        if (((java::fr_cmp(layer_no, 0) < 0) || (java::fr_cmp(layer_no, p_layer_structure->arr.length) >= 0))) {
            java::lang::System::out.print(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x70\x61\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x77\x69\x74\x68\x20\x6e\x61\x6d\x65\x20", 47));
            java::lang::System::out.print(java::as_string(next_token));
            java::lang::System::out.println(QString::fromUtf8("\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64\x20\x69\x6e\x20\x6c\x61\x79\x65\x72\x20\x73\x74\x72\x75\x63\x74\x75\x72\x65\x20", 30));
            (java::fr_assign(layer_ok, false));
        } else {
            (java::fr_assign(layer, p_layer_structure->arr[layer_no]));
        }
    }
    java::util::Collection<java::lang::Object*>* corner_list = java::narrow<java::util::Collection<java::lang::Object*>*>(new java::util::LinkedList<java::lang::Object*>());
    for (; ; ) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            (java::fr_assign(next_token, p_scanner->next_token()));
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        corner_list->add(next_token);
    }
    if ((java::fr_cmp(corner_list->size(), 5) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x70\x61\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x74\x6f\x20\x66\x65\x77\x20\x6e\x75\x6d\x62\x65\x72\x73\x20\x69\x6e\x20\x73\x63\x6f\x70\x65", 54));
        return nullptr;
    }
    if (!layer_ok) {
        return nullptr;
    }
    java::util::Iterator<java::lang::Object*>* it = java::narrow<java::util::Iterator<java::lang::Object*>*>(corner_list->iterator());
    double width = java::fr_num(0);
    java::lang::Object* next_object = java::narrow<java::lang::Object*>(java::narrow<java::lang::Object*>(it->next()));
    if ((java::narrow<java::lang::Double*>(next_object) != nullptr)) {
        (java::fr_assign(width, java::narrow<java::lang::Double*>(next_object)->doubleValue()));
    } else     if ((java::narrow<java::lang::Integer*>(next_object) != nullptr)) {
        (java::fr_assign(width, java::narrow<java::lang::Integer*>(next_object)->intValue()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x70\x61\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
        return nullptr;
    }
    java::Array<double> coordinate_arr = java::Array<double>((corner_list->size() - 1));
    for (int32_t i = 0; (java::fr_cmp(i, coordinate_arr.length) < 0); ++i) {
        (java::fr_assign(next_object, java::narrow<java::lang::Object*>(it->next())));
        if ((java::narrow<java::lang::Double*>(next_object) != nullptr)) {
            (java::fr_assign(coordinate_arr[i], java::narrow<java::lang::Double*>(next_object)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_object) != nullptr)) {
            (java::fr_assign(coordinate_arr[i], java::narrow<java::lang::Integer*>(next_object)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x70\x61\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
            return nullptr;
        }
    }
    return java::narrow<designformats::specctra::PolygonPath*>(new designformats::specctra::PolygonPath(layer, width, coordinate_arr));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x72\x65\x61\x64\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x70\x61\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 53));
    java::lang::System::out.println(e);
    return nullptr;
    }
}

geometry::planar::Area* Shape::transform_area_to_board(java::util::Collection<designformats::specctra::Shape*>* p_area, designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    int32_t hole_count = java::fr_num((p_area->size() - 1));
    if ((java::fr_cmp(hole_count, -1) <= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x74\x72\x61\x6e\x73\x66\x6f\x72\x6d\x5f\x61\x72\x65\x61\x5f\x74\x6f\x5f\x62\x6f\x61\x72\x64\x3a\x20\x70\x5f\x61\x72\x65\x61\x2e\x73\x69\x7a\x65\x28\x29\x20\x3e\x20\x30\x20\x65\x78\x70\x65\x63\x74\x65\x64", 57));
        return nullptr;
    }
    java::util::Iterator<designformats::specctra::Shape*>* it = java::narrow<java::util::Iterator<designformats::specctra::Shape*>*>(p_area->iterator());
    designformats::specctra::Shape* boundary = java::narrow<designformats::specctra::Shape*>(java::narrow<designformats::specctra::Shape*>(it->next()));
    geometry::planar::Shape* boundary_shape = java::narrow<geometry::planar::Shape*>(boundary->transform_to_board(java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform)));
    geometry::planar::Area* result = nullptr;
    if (java::fr_eq(hole_count, 0)) {
        (java::fr_assign(result, boundary_shape));
    } else {
        if (!(java::narrow<geometry::planar::PolylineShape*>(boundary_shape) != nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x74\x72\x61\x6e\x73\x66\x6f\x72\x6d\x5f\x61\x72\x65\x61\x5f\x74\x6f\x5f\x62\x6f\x61\x72\x64\x3a\x20\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x53\x68\x61\x70\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 53));
            return nullptr;
        }
        geometry::planar::PolylineShape* border = java::narrow<geometry::planar::PolylineShape*>(java::narrow<geometry::planar::PolylineShape*>(boundary_shape));
        java::Array<geometry::planar::PolylineShape*> holes = java::Array<geometry::planar::PolylineShape*>(hole_count);
        for (int32_t i = 0; (java::fr_cmp(i, holes.length) < 0); ++i) {
            geometry::planar::Shape* hole_shape = java::narrow<geometry::planar::Shape*>(java::narrow<designformats::specctra::Shape*>(it->next())->transform_to_board(java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform)));
            if (!(java::narrow<geometry::planar::PolylineShape*>(hole_shape) != nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x74\x72\x61\x6e\x73\x66\x6f\x72\x6d\x5f\x61\x72\x65\x61\x5f\x74\x6f\x5f\x62\x6f\x61\x72\x64\x3a\x20\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x53\x68\x61\x70\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 53));
                return nullptr;
            }
            (java::fr_assign(holes[i], java::narrow<geometry::planar::PolylineShape*>(hole_shape)));
        }
        (java::fr_assign(result, new geometry::planar::PolylineArea(border, holes)));
    }
    return java::narrow<geometry::planar::Area*>(result);
}

geometry::planar::Area* Shape::transform_area_to_board_rel(java::util::Collection<designformats::specctra::Shape*>* p_area, designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    int32_t hole_count = java::fr_num((p_area->size() - 1));
    if ((java::fr_cmp(hole_count, -1) <= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x74\x72\x61\x6e\x73\x66\x6f\x72\x6d\x5f\x61\x72\x65\x61\x5f\x74\x6f\x5f\x62\x6f\x61\x72\x64\x5f\x72\x65\x6c\x3a\x20\x70\x5f\x61\x72\x65\x61\x2e\x73\x69\x7a\x65\x28\x29\x20\x3e\x20\x30\x20\x65\x78\x70\x65\x63\x74\x65\x64", 61));
        return nullptr;
    }
    java::util::Iterator<designformats::specctra::Shape*>* it = java::narrow<java::util::Iterator<designformats::specctra::Shape*>*>(p_area->iterator());
    designformats::specctra::Shape* boundary = java::narrow<designformats::specctra::Shape*>(java::narrow<designformats::specctra::Shape*>(it->next()));
    geometry::planar::Shape* boundary_shape = java::narrow<geometry::planar::Shape*>(boundary->transform_to_board_rel(java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform)));
    geometry::planar::Area* result = nullptr;
    if (java::fr_eq(hole_count, 0)) {
        (java::fr_assign(result, boundary_shape));
    } else {
        if (!(java::narrow<geometry::planar::PolylineShape*>(boundary_shape) != nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x74\x72\x61\x6e\x73\x66\x6f\x72\x6d\x5f\x61\x72\x65\x61\x5f\x74\x6f\x5f\x62\x6f\x61\x72\x64\x5f\x72\x65\x6c\x3a\x20\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x53\x68\x61\x70\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 57));
            return nullptr;
        }
        geometry::planar::PolylineShape* border = java::narrow<geometry::planar::PolylineShape*>(java::narrow<geometry::planar::PolylineShape*>(boundary_shape));
        java::Array<geometry::planar::PolylineShape*> holes = java::Array<geometry::planar::PolylineShape*>(hole_count);
        for (int32_t i = 0; (java::fr_cmp(i, holes.length) < 0); ++i) {
            geometry::planar::Shape* hole_shape = java::narrow<geometry::planar::Shape*>(java::narrow<designformats::specctra::Shape*>(it->next())->transform_to_board_rel(java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform)));
            if (!(java::narrow<geometry::planar::PolylineShape*>(hole_shape) != nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x2e\x74\x72\x61\x6e\x73\x66\x6f\x72\x6d\x5f\x61\x72\x65\x61\x5f\x74\x6f\x5f\x62\x6f\x61\x72\x64\x3a\x20\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x53\x68\x61\x70\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 53));
                return nullptr;
            }
            (java::fr_assign(holes[i], java::narrow<geometry::planar::PolylineShape*>(hole_shape)));
        }
        (java::fr_assign(result, new geometry::planar::PolylineArea(border, holes)));
    }
    return java::narrow<geometry::planar::Area*>(result);
}

void Shape::write_hole_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x77\x69\x6e\x64\x6f\x77", 6));
    this->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<datastructures::IdentifierType*>(p_identifier_type));
    p_file->end_scope();
}

Shape_ReadAreaScopeResult::Shape_ReadAreaScopeResult(QString p_area_name, java::util::Collection<designformats::specctra::Shape*>* p_shape_list, QString p_clearance_class_name) {
    (java::fr_assign(this->area_name, p_area_name));
    (java::fr_assign(this->shape_list, p_shape_list));
    (java::fr_assign(this->clearance_class_name, p_clearance_class_name));
}
}}
