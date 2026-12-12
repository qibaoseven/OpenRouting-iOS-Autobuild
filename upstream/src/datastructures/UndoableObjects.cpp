#include "datastructures/UndoableObjects.h"
#include "datastructures/fr_package.h"

namespace datastructures {
UndoableObjects::UndoableObjects() {
    this->redo_possible = false;
    (java::fr_assign(this->stack_level, 0));
    (java::fr_assign(this->objects, new java::util::TreeMap<datastructures::UndoableObjects_Storable*, datastructures::UndoableObjects_UndoableObjectNode*>()));
    (java::fr_assign(this->deleted_objects_stack, new java::util::Vector<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>()));
}

java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* UndoableObjects::start_read_object() {
    java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>* object_list = java::narrow<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>(objects->values());
    // The iterator refers to the map, not to the values view.
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* result = object_list->iterator();
    delete object_list;
    return result;
}

datastructures::UndoableObjects_Storable* UndoableObjects::read_object(java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* p_it) {
    while (p_it->hasNext()) {
            datastructures::UndoableObjects_UndoableObjectNode* curr_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(p_it->next()));
            if (((!java::fr_eq(curr_node, nullptr)) && (java::fr_cmp(curr_node->level, this->stack_level) <= 0))) {
                return java::narrow<datastructures::UndoableObjects_Storable*>(curr_node->object);
            }
        }
    return nullptr;
}

void UndoableObjects::insert(datastructures::UndoableObjects_Storable* p_object) {
    this->disable_redo();
    datastructures::UndoableObjects_UndoableObjectNode* curr_undoable_object = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(new datastructures::UndoableObjects_UndoableObjectNode(p_object, this->stack_level));
    objects->put(p_object, curr_undoable_object);
}

bool UndoableObjects::delete_(datastructures::UndoableObjects_Storable* p_object) {
    this->disable_redo();
    java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>* curr_delete_list = nullptr;
    if (deleted_objects_stack->isEmpty()) {
        (java::fr_assign(curr_delete_list, nullptr));
    } else {
        (java::fr_assign(curr_delete_list, deleted_objects_stack->lastElement()));
    }
    datastructures::UndoableObjects_UndoableObjectNode* object_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(objects->get(p_object));
    if (java::fr_eq(object_node, nullptr)) {
        return java::fr_num(false);
    }
    if (!java::util::java_ptr_same(object_node->object, p_object)) {
        java::lang::System::out.println(QString::fromUtf8("\x55\x6e\x64\x6f\x61\x62\x6c\x65\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x2e\x64\x65\x6c\x65\x74\x65\x3a\x20\x4f\x62\x6a\x65\x63\x74\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 46));
        return java::fr_num(false);
    }
    if ((!java::fr_eq(curr_delete_list, nullptr))) {
        if ((java::fr_cmp(object_node->level, this->stack_level) < 0)) {
            curr_delete_list->add(object_node);
        } else         if ((!java::fr_eq(object_node->undo_object, nullptr))) {
            curr_delete_list->add(object_node->undo_object);
        }
    }
    if (this->track_dropped && (curr_delete_list == nullptr || object_node->level >= this->stack_level))
        this->dropped.insert(p_object);
    objects->remove(p_object);
    return java::fr_num(true);
}

void UndoableObjects::generate_snapshot() {
    this->disable_redo();
    java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>* curr_deleted_objects_list = java::narrow<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>(new java::util::LinkedList<datastructures::UndoableObjects_UndoableObjectNode*>());
    deleted_objects_stack->add(curr_deleted_objects_list);
    ++this->stack_level;
}

bool UndoableObjects::undo(java::util::Collection<datastructures::UndoableObjects_Storable*>* p_cancelled_objects, java::util::Collection<datastructures::UndoableObjects_Storable*>* p_restored_objects) {
    if (java::fr_eq(this->stack_level, 0)) {
        return java::fr_num(false);
    }
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = this->start_read_object();
    while (it->hasNext()) {
            datastructures::UndoableObjects_UndoableObjectNode* curr_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(it->next()));
            if (java::fr_eq(curr_node->level, this->stack_level)) {
                if ((!java::fr_eq(curr_node->undo_object, nullptr))) {
                    (java::fr_assign(curr_node->undo_object->redo_object, curr_node));
                    // put() would keep the replaced object as key
                    objects->remove(curr_node->object);
                    objects->put(curr_node->undo_object->object, curr_node->undo_object);
                    if ((!java::fr_eq(p_restored_objects, nullptr))) {
                        p_restored_objects->add(curr_node->undo_object->object);
                    }
                }
                if ((!java::fr_eq(p_cancelled_objects, nullptr))) {
                    p_cancelled_objects->add(curr_node->object);
                }
            }
        }
    delete it;
    java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>* curr_delete_list = java::narrow<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>(deleted_objects_stack->elementAt((this->stack_level - 1)));
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it2 = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(curr_delete_list->iterator());
    while (it2->hasNext()) {
            datastructures::UndoableObjects_UndoableObjectNode* curr_deleted_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(it2->next()));
            this->objects->put(curr_deleted_node->object, curr_deleted_node);
            if ((!java::fr_eq(p_restored_objects, nullptr))) {
                p_restored_objects->add(curr_deleted_node->object);
            }
        }
    delete it2;
    --this->stack_level;
    (java::fr_assign(this->redo_possible, true));
    return java::fr_num(true);
}

bool UndoableObjects::redo(java::util::Collection<datastructures::UndoableObjects_Storable*>* p_cancelled_objects, java::util::Collection<datastructures::UndoableObjects_Storable*>* p_restored_objects) {
    if ((java::fr_cmp(this->stack_level, deleted_objects_stack->size()) >= 0)) {
        return java::fr_num(false);
    }
    ++this->stack_level;
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = this->start_read_object();
    while (it->hasNext()) {
            datastructures::UndoableObjects_UndoableObjectNode* curr_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(it->next()));
            if (((!java::fr_eq(curr_node->redo_object, nullptr)) && java::fr_eq(curr_node->redo_object->level, this->stack_level))) {
                objects->remove(curr_node->object);
                objects->put(curr_node->redo_object->object, curr_node->redo_object);
                if ((!java::fr_eq(p_cancelled_objects, nullptr))) {
                    p_cancelled_objects->add(curr_node->object);
                }
                if ((!java::fr_eq(p_restored_objects, nullptr))) {
                    p_restored_objects->add(curr_node->redo_object->object);
                }
            } else             if (java::fr_eq(curr_node->level, this->stack_level)) {
                p_restored_objects->add(curr_node->object);
            }
        }
    delete it;
    java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>* curr_delete_list = java::narrow<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>(deleted_objects_stack->elementAt((this->stack_level - 1)));
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it2 = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(curr_delete_list->iterator());
    while (it2->hasNext()) {
            datastructures::UndoableObjects_UndoableObjectNode* curr_deleted_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(it2->next()));
            while (((!java::fr_eq(curr_deleted_node->redo_object, nullptr)) && (java::fr_cmp(curr_deleted_node->redo_object->level, this->stack_level) <= 0))) {
                    (java::fr_assign(curr_deleted_node, curr_deleted_node->redo_object));
                }
            if (java::fr_eq(this->objects->remove(curr_deleted_node->object), nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x70\x72\x65\x76\x69\x6f\x75\x73\x20\x64\x65\x6c\x65\x74\x65\x64\x20\x6f\x62\x6a\x65\x63\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 33));
            }
            if ((java::fr_eq(p_restored_objects, nullptr) || !p_restored_objects->remove(curr_deleted_node->object))) {
                if ((!java::fr_eq(p_cancelled_objects, nullptr))) {
                    p_cancelled_objects->add(curr_deleted_node->object);
                }
            }
        }
    delete it2;
    return java::fr_num(true);
}

bool UndoableObjects::pop_snapshot() {
    this->disable_redo();
    if (java::fr_eq(this->stack_level, 0)) {
        return java::fr_num(false);
    }
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = this->start_read_object();
    while (it->hasNext()) {
            datastructures::UndoableObjects_UndoableObjectNode* curr_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(it->next()));
            if (java::fr_eq(curr_node->level, (this->stack_level - 1))) {
                if (((!java::fr_eq(curr_node->redo_object, nullptr)) && java::fr_eq(curr_node->redo_object->level, this->stack_level))) {
                    (java::fr_assign(curr_node->redo_object->undo_object, curr_node->undo_object));
                    if ((!java::fr_eq(curr_node->undo_object, nullptr))) {
                        (java::fr_assign(curr_node->undo_object->redo_object, curr_node->redo_object));
                    }
                }
            } else             if ((java::fr_cmp(curr_node->level, this->stack_level) >= 0)) {
                // changed on both levels: the state between them is no longer reachable by undo
                datastructures::UndoableObjects_UndoableObjectNode* between = curr_node->undo_object;
                if (between != nullptr && between->level == this->stack_level - 1) {
                    curr_node->undo_object = between->undo_object;
                    if (between->undo_object != nullptr)
                        between->undo_object->redo_object = curr_node;
                    if (this->track_dropped)
                        this->dropped.insert(between->object);
                    delete between;
                }
                --curr_node->level;
            }
        }
    delete it;
    int32_t deleted_objects_stack_size = java::fr_num(deleted_objects_stack->size());
    if ((java::fr_cmp(deleted_objects_stack_size, 2) >= 0)) {
        java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>* from_delete_list = java::narrow<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>(deleted_objects_stack->elementAt((deleted_objects_stack_size - 1)));
        java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>* to_delete_list = java::narrow<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>(deleted_objects_stack->elementAt((deleted_objects_stack_size - 2)));
        for (auto* fr_fe_curr_deleted_node : java::iterate(from_delete_list)) {
            datastructures::UndoableObjects_UndoableObjectNode* curr_deleted_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(fr_fe_curr_deleted_node);
{
            if ((java::fr_cmp(curr_deleted_node->level, (this->stack_level - 1)) < 0)) {
                to_delete_list->add(curr_deleted_node);
            } else {
                if ((!java::fr_eq(curr_deleted_node->undo_object, nullptr)))
                    to_delete_list->add(curr_deleted_node->undo_object);
                if (this->track_dropped)
                    this->dropped.insert(curr_deleted_node->object);
            }
        }
        }
    } else if (this->track_dropped && deleted_objects_stack_size == 1) {
        for (auto* fr_fe_curr_deleted_node : java::iterate(deleted_objects_stack->elementAt(0)))
            this->dropped.insert(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(fr_fe_curr_deleted_node)->object);
    }
    deleted_objects_stack->remove((deleted_objects_stack_size - 1));
    --this->stack_level;
    return java::fr_num(true);
}

void UndoableObjects::save_for_undo(datastructures::UndoableObjects_Storable* p_object) {
    this->disable_redo();
    datastructures::UndoableObjects_UndoableObjectNode* curr_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(objects->get(p_object));
    if (java::fr_eq(curr_node, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x55\x6e\x64\x6f\x61\x62\x6c\x65\x4f\x62\x6a\x65\x63\x74\x73\x2e\x73\x61\x76\x65\x5f\x66\x6f\x72\x5f\x75\x6e\x64\x6f\x3a\x20\x6f\x62\x6a\x65\x63\x74\x20\x6e\x6f\x64\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 52));
        return;
    }
    if ((java::fr_cmp(curr_node->level, this->stack_level) < 0)) {
        datastructures::UndoableObjects_UndoableObjectNode* old_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(new datastructures::UndoableObjects_UndoableObjectNode(java::narrow<datastructures::UndoableObjects_Storable*>(p_object->clone()), curr_node->level));
        (java::fr_assign(old_node->undo_object, curr_node->undo_object));
        (java::fr_assign(old_node->redo_object, curr_node));
        (java::fr_assign(curr_node->undo_object, old_node));
        (java::fr_assign(curr_node->level, this->stack_level));
        return;
    }
}

void UndoableObjects::disable_redo() {
    if (!this->redo_possible) {
        return;
    }
    (java::fr_assign(this->redo_possible, false));
    for (int32_t i = (deleted_objects_stack->size() - 1); (java::fr_cmp(i, this->stack_level) >= 0); --i) {
        deleted_objects_stack->remove(i);
    }
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = this->start_read_object();
    while (it->hasNext()) {
            datastructures::UndoableObjects_UndoableObjectNode* curr_node = java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(it->next()));
            if ((java::fr_cmp(curr_node->level, this->stack_level) > 0)) {
                if (this->track_dropped)
                    this->dropped.insert(curr_node->object);
                it->remove();
            } else {
                // redo is gone, so the redo chains of lower levels are dead as well
                if (this->track_dropped) {
                    for (auto* r = curr_node->redo_object; r != nullptr; r = r->redo_object)
                        this->dropped.insert(r->object);
                }
                (java::fr_assign(curr_node->redo_object, nullptr));
            }
        }
    delete it;
}

void UndoableObjects::collect_referenced(std::unordered_set<datastructures::UndoableObjects_Storable*>& p_out) {
    auto note = [&](datastructures::UndoableObjects_UndoableObjectNode* p_node) {
        for (auto* u = p_node; u != nullptr; u = u->undo_object)
            p_out.insert(u->object);
        for (auto* r = p_node->redo_object; r != nullptr; r = r->redo_object)
            p_out.insert(r->object);
    };
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = this->start_read_object();
    while (it->hasNext())
        note(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(it->next()));
    delete it;
    for (int32_t i = 0; i < deleted_objects_stack->size(); ++i) {
        for (auto* fr_fe_node : java::iterate(deleted_objects_stack->elementAt(i)))
            note(java::narrow<datastructures::UndoableObjects_UndoableObjectNode*>(fr_fe_node));
    }
}



UndoableObjects_UndoableObjectNode::UndoableObjects_UndoableObjectNode(datastructures::UndoableObjects_Storable* p_object, int32_t p_level) {
    (java::fr_assign(this->object, p_object));
    (java::fr_assign(this->level, p_level));
    (java::fr_assign(this->undo_object, nullptr));
    (java::fr_assign(this->redo_object, nullptr));
}
}
