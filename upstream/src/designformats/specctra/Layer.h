#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class Layer : public virtual java::lang::Object {
public:
    static designformats::specctra::Layer* PCB;
    static designformats::specctra::Layer* SIGNAL;
    Layer(QString p_name, int32_t p_no, bool p_is_signal, java::util::Collection<QString>* p_net_names);
    Layer(QString p_name, int32_t p_no, bool p_is_signal);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par, int32_t p_layer_no, bool p_write_rule);
    QString name{};
    int32_t no = 0;
    bool is_signal = false;
    java::util::Collection<QString>* net_names = nullptr;
    Layer() = default;
    virtual ~Layer() = default;
};
}}
