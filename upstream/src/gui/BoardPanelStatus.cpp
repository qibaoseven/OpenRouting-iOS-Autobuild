#include "gui/BoardPanelStatus.h"
#include "gui/fr_package.h"

namespace gui {

BoardPanelStatus::BoardPanelStatus(java::util::Locale p_locale)
{
    auto resources = bundle("gui.resources.BoardPanelStatus", p_locale);
    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(4, 0, 4, 0);
    lay->setSpacing(8);
    status_message = new QLabel(resources.getString(QStringLiteral("status_line")));
    status_message->setAlignment(Qt::AlignCenter);
    add_message = new QLabel(resources.getString(QStringLiteral("additional_text_field")));
    add_message->setMinimumWidth(220);
    add_message->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);
    current_layer = new QLabel(resources.getString(QStringLiteral("current_layer")));
    current_layer->setMinimumWidth(220);
    current_layer->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);
    auto* cursor = new QLabel(resources.getString(QStringLiteral("cursor")));
    mouse_position = new QLabel(QStringLiteral("(0,0)"));
    mouse_position->setMinimumWidth(140);
    lay->addWidget(status_message, 1);
    lay->addWidget(add_message, 0);
    lay->addWidget(current_layer, 0);
    lay->addWidget(cursor, 0);
    lay->addWidget(mouse_position, 0);
    setFixedHeight(22);
}

}
