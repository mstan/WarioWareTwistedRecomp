#include "game_entry.h"

namespace {
void configure(gbarecomp::RunOptions& opts, bool mobile) {
    opts.direct_audio = true;
    opts.cartridge_gyro = true;
    opts.builtin_game_name = GBARECOMP_BUILTIN_NAME;
    opts.builtin_rom_sha1 = GBARECOMP_BUILTIN_SHA1;
    opts.builtin_rom_crc32 = GBARECOMP_BUILTIN_CRC32;
    opts.launcher_region = GBARECOMP_BUILTIN_REGION;
    opts.launcher_game_config = GBARECOMP_DEFAULT_GAME_CONFIG;
    opts.launcher_save_path =
        "saves/warioware_twisted_usa.sav";
    opts.launcher_expose_gyro = true;
    opts.mod_game_id = "warioware-twisted-us";
    // The validated controller/phone response felt best at the former 0.75x
    // setting. Treat that response as WarioWare's authored 1.00x baseline on
    // every platform so the player-facing slider is a relative multiplier.
    opts.gyro_sensitivity_calibration = 0.75f;
    if (mobile) opts.ui_touch_friendly = true;
}

int prepare_arguments(std::vector<std::string>& args, gbarecomp::RunOptions&, bool mobile) {
    if (mobile) {
        args.emplace_back("--gyro-sensitivity");
        args.emplace_back("1.0");
    }
    return -1;
}

} // namespace

namespace gbarecomp {
GameEntry game_entry() { return {configure, prepare_arguments}; }
}
