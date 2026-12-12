#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include <unordered_set>

namespace datastructures {
class UndoableObjects : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777162LL;
    UndoableObjects();
    virtual java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* start_read_object();
    virtual datastructures::UndoableObjects_Storable* read_object(java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* p_it);
    virtual void insert(datastructures::UndoableObjects_Storable* p_object);
    virtual bool delete_(datastructures::UndoableObjects_Storable* p_object);
    virtual void generate_snapshot();
    virtual bool undo(java::util::Collection<datastructures::UndoableObjects_Storable*>* p_cancelled_objects, java::util::Collection<datastructures::UndoableObjects_Storable*>* p_restored_objects);
    virtual bool redo(java::util::Collection<datastructures::UndoableObjects_Storable*>* p_cancelled_objects, java::util::Collection<datastructures::UndoableObjects_Storable*>* p_restored_objects);
    virtual bool pop_snapshot();
    virtual void save_for_undo(datastructures::UndoableObjects_Storable* p_object);
    virtual void disable_redo();
    // every object the map, the undo chains or the delete lists still hold
    void collect_referenced(std::unordered_set<datastructures::UndoableObjects_Storable*>& p_out);
    java::util::TreeMap<datastructures::UndoableObjects_Storable*, datastructures::UndoableObjects_UndoableObjectNode*>* objects = nullptr;
    int32_t stack_level = 0;
    java::util::Vector<java::util::Collection<datastructures::UndoableObjects_UndoableObjectNode*>*>* deleted_objects_stack = nullptr;
    bool redo_possible = false;
    // While set, objects dropped from the undo data are kept here. Java lets the collector take
    // them; the owner frees them where nobody holds a pointer, after collect_referenced() rules out a reference.
    bool track_dropped = false;
    std::unordered_set<datastructures::UndoableObjects_Storable*> dropped;
    virtual ~UndoableObjects() = default;
};
class UndoableObjects_Storable : public virtual java::lang::Object {
public:
    virtual java::lang::Object* clone() = 0;
    virtual int32_t compareTo(java::lang::Object* p_other) = 0;
    virtual ~UndoableObjects_Storable() = default;
};
class UndoableObjects_UndoableObjectNode : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777252LL;
    UndoableObjects_UndoableObjectNode(datastructures::UndoableObjects_Storable* p_object, int32_t p_level);
    datastructures::UndoableObjects_Storable* object = nullptr;
    int32_t level = 0;
    datastructures::UndoableObjects_UndoableObjectNode* undo_object = nullptr;
    datastructures::UndoableObjects_UndoableObjectNode* redo_object = nullptr;
    UndoableObjects_UndoableObjectNode() = default;
    virtual ~UndoableObjects_UndoableObjectNode() = default;
};
}
