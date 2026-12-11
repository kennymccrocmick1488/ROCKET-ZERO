
#include "rocket_info.h"

#include <furi.h>
#include <dialogs/dialogs.h>
#include <power/power_service/power.h>

int32_t rocket_info_app(void* p) {
    UNUSED(p);

    Power* power = furi_record_open(RECORD_POWER);
    PowerInfo info = {0};
    power_get_info(power, &info);

    DialogsApp* dialogs = furi_record_open(RECORD_DIALOGS);
    DialogMessage* message = dialog_message_alloc();

    char text[128];

    snprintf(
        text,
        sizeof(text),
        "ROCKET ZERO\n"
        "Battery: %u%%\n"
        "Health: %u%%\n"
        "Charging: %s",
        info.charge,
        info.health,
        info.is_charging ? "YES" : "NO");

    dialog_message_set_header(
        message, "ROCKET INFO", 0, 0, AlignLeft, AlignTop);

    dialog_message_set_text(
        message, text, 0, 20, AlignLeft, AlignTop);

    dialog_message_set_buttons(message, NULL, NULL, "Back");
    dialog_message_show(dialogs, message);

    dialog_message_free(message);
    furi_record_close(RECORD_DIALOGS);
    furi_record_close(RECORD_POWER);

    return 0;
}
