#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class Layer : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777235LL;
    Layer(QString p_name, bool p_is_signal);
    QString toString() override;
    QString name{};
    bool is_signal = false;
    Layer() = default;
    virtual ~Layer() = default;
};
}
