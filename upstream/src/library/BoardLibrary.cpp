#include "library/BoardLibrary.h"
#include "library/fr_package.h"
#include "board/BasicBoard.h"
#include "board/DrillItem.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/UndoableObjects.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"

namespace library {
BoardLibrary::BoardLibrary(library::Padstacks* p_padstacks, library::Packages* p_packages) {
    this->padstacks = nullptr;
    this->packages = nullptr;
    this->logical_parts = new library::LogicalParts();
    this->via_padstacks = nullptr;
    (java::fr_assign(this->padstacks, p_padstacks));
    (java::fr_assign(this->packages, p_packages));
    (java::fr_assign(this->logical_parts, new library::LogicalParts()));
}

BoardLibrary::BoardLibrary() {
    this->padstacks = nullptr;
    this->packages = nullptr;
    this->logical_parts = new library::LogicalParts();
    this->via_padstacks = nullptr;

}

void BoardLibrary::set_via_padstacks(java::Array<library::Padstack*> p_padstacks) {
    (java::fr_assign(this->via_padstacks, new java::util::Vector<library::Padstack*>()));
    for (int32_t i = 0; (java::fr_cmp(i, p_padstacks.length) < 0); ++i) {
        this->via_padstacks->add(p_padstacks[i]);
    }
}

int32_t BoardLibrary::via_padstack_count() {
    if (java::fr_eq(this->via_padstacks, nullptr)) {
        return java::fr_num(0);
    }
    return java::fr_num(this->via_padstacks->size());
}

library::Padstack* BoardLibrary::get_via_padstack(int32_t p_no) {
    if (((java::fr_eq(this->via_padstacks, nullptr) || (java::fr_cmp(p_no, 0) < 0)) || (java::fr_cmp(p_no, this->via_padstacks->size()) >= 0))) {
        return nullptr;
    }
    return java::narrow<library::Padstack*>(this->via_padstacks->get(p_no));
}

library::Padstack* BoardLibrary::get_via_padstack(QString p_name) {
    if (java::fr_eq(this->via_padstacks, nullptr)) {
        return nullptr;
    }
    for (auto* fr_fe_curr_padstack : java::iterate(this->via_padstacks)) {
        library::Padstack* curr_padstack = java::narrow<library::Padstack*>(fr_fe_curr_padstack);
{
        if (((curr_padstack->name) == (p_name))) {
            return java::narrow<library::Padstack*>(curr_padstack);
        }
    }
    }
    return nullptr;
}

java::Array<library::Padstack*> BoardLibrary::get_via_padstacks() {
    if (java::fr_eq(this->via_padstacks, nullptr)) {
        return java::Array<library::Padstack*>(0);
    }
    java::Array<library::Padstack*> result = java::Array<library::Padstack*>(via_padstacks->size());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], via_padstacks->get(i)));
    }
    return result;
}

bool BoardLibrary::add_via_padstack(library::Padstack* p_padstack) {
    if ((!java::fr_eq(this->get_via_padstack(p_padstack->name), nullptr))) {
        return java::fr_num(false);
    }
    this->via_padstacks->add(p_padstack);
    return java::fr_num(true);
}

bool BoardLibrary::remove_via_padstack(library::Padstack* p_padstack, board::BasicBoard* p_board) {
    bool result = java::fr_num(via_padstacks->remove(p_padstack));
    return java::fr_num(result);
}

library::Padstack* BoardLibrary::get_mirrored_via_padstack(library::Padstack* p_via_padstack) {
    int32_t layer_count = java::fr_num(this->padstacks->board_layer_structure->arr.length);
    if ((java::fr_eq(p_via_padstack->from_layer(), 0) && java::fr_eq(p_via_padstack->to_layer(), (layer_count - 1)))) {
        return java::narrow<library::Padstack*>(p_via_padstack);
    }
    int32_t new_from_layer = java::fr_num(((layer_count - p_via_padstack->to_layer()) - 1));
    int32_t new_to_layer = java::fr_num(((layer_count - p_via_padstack->from_layer()) - 1));
    for (auto* fr_fe_curr_via_padstack : java::iterate(this->via_padstacks)) {
        library::Padstack* curr_via_padstack = java::narrow<library::Padstack*>(fr_fe_curr_via_padstack);
{
        if ((java::fr_eq(curr_via_padstack->from_layer(), new_from_layer) && java::fr_eq(curr_via_padstack->to_layer(), new_to_layer))) {
            return java::narrow<library::Padstack*>(curr_via_padstack);
        }
    }
    }
    return nullptr;
}

bool BoardLibrary::is_used(library::Padstack* p_padstack, board::BasicBoard* p_board) {
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(p_board->item_list->start_read_object());
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_item = java::narrow<datastructures::UndoableObjects_Storable*>(p_board->item_list->read_object(it));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
            if (java::fr_eq(java::narrow<board::DrillItem*>(curr_item)->get_padstack(), p_padstack)) {
                return java::fr_num(true);
            }
        }
    }
    for (int32_t i = 1; (java::fr_cmp(i, this->packages->count()) <= 0); ++i) {
        library::Package* curr_package = java::narrow<library::Package*>(this->packages->get(java::fr_num(i)));
        for (int32_t j = 0; (java::fr_cmp(j, curr_package->pin_count()) < 0); ++j) {
            if (java::fr_eq(curr_package->get_pin(java::fr_num(j))->padstack_no, p_padstack->no)) {
                return java::fr_num(true);
            }
        }
    }
    return java::fr_num(false);
}
}
