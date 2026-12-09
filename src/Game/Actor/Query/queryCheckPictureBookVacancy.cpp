// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPictureBookVacancy.h"

namespace uking::query {

void CheckPictureBookVacancy::loadParams() {
    getDynamicParam(&mVacancyNum, "VacancyNum");
    getDynamicParam(&mCategory, "Category");
}

void CheckPictureBookVacancy::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "VacancyNum");
    loadString(arg.param_accessor, "Category");
}

BOTW_EXPORT_OVERLOAD(0x02a6aec8, void (CheckPictureBookVacancy::*)(const evfl::QueryArg&),
                     &CheckPictureBookVacancy::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a6af50, void (CheckPictureBookVacancy::*)(),
                     &CheckPictureBookVacancy::loadParams);

} // namespace uking::query
