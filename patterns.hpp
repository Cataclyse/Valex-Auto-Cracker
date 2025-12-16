#pragma once
#include <cstdint>

// Timestamp: 2025-12-16 21:16:19
// EXE_NAME: Valex_External.exe
// Valex Version: 38d71f95cf424504

namespace patterns
{
    inline const char* LEA_AUTHENTICATION_SUCCESS = "48 8D 05 ? A8 24 00"; // lea rax, [0x140342098] ; "Authentication successful."
    inline const char* LEA_AUTHENTICATION_FAILED = "48 8D 15 ? C7 0E 00"; // lea rdx, [0x1402E4110] ; "Authentication failed"
    inline const char* LEA_ROBLOX_WINDOW = "48 8D 15 ? A9 24 00"; // lea rdx, [0x140341C78] ; "Roblox"
    inline const char* LEA_STORAGE_LOADED = "48 8D 05 6F A9 24 00"; // lea rax, [0x140342048] ; "Storage loaded."
    inline const char* LEA_CONFIG_INITIALIZED = "48 8D 05 1B A9 24 00"; // lea rax, [0x140342030] ; "Config initialized."
    inline const char* LEA_SECURITY_INITIALIZED = "48 8D 05 AB A9 24 00"; // lea rax, [0x140341F78] ; "Security initialized."
    inline const char* LEA_LINKS_OPENED = "48 8D 05 ? AA 24 00"; // lea rax, [0x140341F90] ; "Links opened successfully."
    inline const char* LEA_VALEX_AUTH = "48 8D 0D ? 43 07 00"; // lea rcx, [0x140341BB0] ; "Valex::auth"
    inline const char* LEA_VALEX_SHUTDOWN = "48 8D 15 ? AC 24 00"; // lea rdx, [0x140341CC0] ; "Valex::shutdown"
    inline const char* LEA_VALEX_TP_HANDLER = "48 8D 0D 94 41 07 00"; // lea rcx, [0x140341CF0] ; "Valex::tp_handler"
    inline const char* LEA_VALEX_CORE = "48 8D 0D ? AC 24 00"; // lea rcx, [0x140341D50] ; "Valex::core"
    inline const char* LEA_VALEX_PLAYERS = "48 8D 05 ? A5 24 00"; // lea rax, [0x140342118] ; "Valex::players"
    inline const char* LEA_VALEX_CRASH = "48 8D 0D ? 4C 24 00"; // lea rcx, [0x1403421D0] ; "Valex::crash"
    inline const char* LEA_VALEX_CONFIGS = "48 8D 0D ? EC 2F 00"; // lea rcx, [0x14034EC88] ; "Valex::configs"
    inline const char* LEA_VALEX_MANAGER = "48 8D 0D D0 ED 2F 00"; // lea rcx, [0x14034EE40] ; "Valex::manager"
    inline const char* LEA_VALEX_SECURITY = "48 8D 0D E0 ED 2F 00"; // lea rcx, [0x14034EEB0] ; "Valex::security"
    inline const char* LEA_EXTKEY_URL = "4C 8D 05 86 AA 24 00"; // lea r8, [0x140341EC0] ; "https://extkey.Valex.io/"
    inline const char* LEA_VALEX_LOADER = "48 8D 0D ? C7 24 00"; // lea rcx, [0x140341C48] ; "Valex Loader"
    inline const char* LEA_LICENSE = "48 8D 15 2E C6 24 00"; // lea rdx, [0x140341C40] ; "license"
    inline const char* LEA_VERSION_MISMATCH = "48 8D 05 DE BF 18 00"; // lea rax, [0x14034EF28] ; "Valex Version Mismatch"
    inline const char* LEA_DISCORD_URL = "4C 8D 05 45 AA 24 00"; // lea r8, [0x140341EA0] ; "https://discord.gg/Valex"
    inline const char* LEA_1CHEATS_URL = "4C 8D 05 34 AB 24 00"; // lea r8, [0x140341FB0] ; "https://1cheats.com/store/product/41-Valex-external-key-bypass-lifetime-license/"
    inline const char* LEA_VALEX_V5_TITLE = "4C 8D 05 ? 12 1D 00"; // lea r8, [0x140349C00] ; "VALEX V5 | "
    inline const char* LEA_VALEX_V5_PUBLISH = "48 8D 35 ? ? 1D 00"; // lea rsi, [0x140349DA0] ; "Valex [V5] ROBLOX (LIVE) {PUBLISH}"
    inline const char* LEA_VALEX_V5 = "4C 8D 05 ? 12 1D 00"; // lea r8, [0x140349C00] ; "VALEX V5"
    inline const char* LEA_VALEX_LOGGER_RTTI = "2E 3F 41 56 3F 24 5F 52 65 66 5F 63 6F 75 6E 74 5F 6F 62 6A 32 40 56 6C 6F 67 67 65 72 5F 74 40 56 61 6C 65 78 40 40 40 73 74 64 40 40"; // rtti ; ".?AV?$_Ref_count_obj2@Vlogger_t@Valex@@@std@@"
    inline const char* CALL_AUTH_CHECK = "E8 16 DD ? ? ? ? ? ? ? ? ?"; // call sub_5369713760
    inline const char* JNZ_AUTH_BYPASS = "0F 85 87 ? ? ? 48 8D 05"; // jnz loc_1400F77D9
    inline const char* CALL_KEYAUTH_INIT = "E8 2A 6A ? ?"; // call sub_14029BEE0
    inline const char* JNZ_KEYAUTH_INIT = "75 07 32 C0 E9 9C"; // jnz loc_1400F54C6
}

namespace rva
{
    inline constexpr uint64_t LEA_AUTHENTICATION_SUCCESS = 0x1400F77D9;
    inline constexpr uint64_t LEA_AUTHENTICATION_FAILED = 0x1401F7993;
    inline constexpr uint64_t LEA_ROBLOX_WINDOW = 0x1400F728A;
    inline constexpr uint64_t LEA_STORAGE_LOADED = 0x1400F76D2;
    inline constexpr uint64_t LEA_CONFIG_INITIALIZED = 0x1400F770E;
    inline constexpr uint64_t LEA_SECURITY_INITIALIZED = 0x1400F75C6;
    inline constexpr uint64_t LEA_LINKS_OPENED = 0x1400F749A;
    inline constexpr uint64_t LEA_VALEX_AUTH = 0x1402CD802;
    inline constexpr uint64_t LEA_VALEX_SHUTDOWN = 0x1400F702D;
    inline constexpr uint64_t LEA_VALEX_TP_HANDLER = 0x1402CDB55;
    inline constexpr uint64_t LEA_VALEX_CORE = 0x1400F7121;
    inline constexpr uint64_t LEA_VALEX_PLAYERS = 0x1400F7BAC;
    inline constexpr uint64_t LEA_VALEX_CRASH = 0x1400FD513;
    inline constexpr uint64_t LEA_VALEX_CONFIGS = 0x14004FF89;
    inline constexpr uint64_t LEA_VALEX_MANAGER = 0x140050069;
    inline constexpr uint64_t LEA_VALEX_SECURITY = 0x1400500C9;
    inline constexpr uint64_t LEA_EXTKEY_URL = 0x1400F7433;
    inline constexpr uint64_t LEA_VALEX_LOADER = 0x1400F549D;
    inline constexpr uint64_t LEA_LICENSE = 0x1400F560B;
    inline constexpr uint64_t LEA_VERSION_MISMATCH = 0x1401C2F43;
    inline constexpr uint64_t LEA_DISCORD_URL = 0x1400F7454;
    inline constexpr uint64_t LEA_1CHEATS_URL = 0x1400F7475;
    inline constexpr uint64_t LEA_VALEX_V5_TITLE = 0x1401789F1;
    inline constexpr uint64_t LEA_VALEX_V5_PUBLISH = 0x140179812;
    inline constexpr uint64_t LEA_VALEX_V5 = 0x1401789F1;
    inline constexpr uint64_t LEA_VALEX_LOGGER_RTTI = 0x140429FF0;
    inline constexpr uint64_t CALL_AUTH_CHECK = 0x1400F7745;
    inline constexpr uint64_t JNZ_AUTH_BYPASS = 0x1400F774C;
    inline constexpr uint64_t CALL_KEYAUTH_INIT = 0x1400F54B1;
    inline constexpr uint64_t JNZ_KEYAUTH_INIT = 0x1400F54BD;
}

namespace offsets
{
    inline constexpr uint32_t LEA_AUTHENTICATION_SUCCESS = 0xF77D9;
    inline constexpr uint32_t LEA_AUTHENTICATION_FAILED = 0x1F7993;
    inline constexpr uint32_t LEA_ROBLOX_WINDOW = 0xF728A;
    inline constexpr uint32_t LEA_STORAGE_LOADED = 0xF76D2;
    inline constexpr uint32_t LEA_CONFIG_INITIALIZED = 0xF770E;
    inline constexpr uint32_t LEA_SECURITY_INITIALIZED = 0xF75C6;
    inline constexpr uint32_t LEA_LINKS_OPENED = 0xF749A;
    inline constexpr uint32_t LEA_VALEX_AUTH = 0x2CD802;
    inline constexpr uint32_t LEA_VALEX_SHUTDOWN = 0xF702D;
    inline constexpr uint32_t LEA_VALEX_TP_HANDLER = 0x2CDB55;
    inline constexpr uint32_t LEA_VALEX_CORE = 0xF7121;
    inline constexpr uint32_t LEA_VALEX_PLAYERS = 0xF7BAC;
    inline constexpr uint32_t LEA_VALEX_CRASH = 0xFD513;
    inline constexpr uint32_t LEA_VALEX_CONFIGS = 0x4FF89;
    inline constexpr uint32_t LEA_VALEX_MANAGER = 0x50069;
    inline constexpr uint32_t LEA_VALEX_SECURITY = 0x500C9;
    inline constexpr uint32_t LEA_EXTKEY_URL = 0xF7433;
    inline constexpr uint32_t LEA_VALEX_LOADER = 0xF549D;
    inline constexpr uint32_t LEA_LICENSE = 0xF560B;
    inline constexpr uint32_t LEA_VERSION_MISMATCH = 0x1C2F43;
    inline constexpr uint32_t LEA_DISCORD_URL = 0xF7454;
    inline constexpr uint32_t LEA_1CHEATS_URL = 0xF7475;
    inline constexpr uint32_t LEA_VALEX_V5_TITLE = 0x1789F1;
    inline constexpr uint32_t LEA_VALEX_V5_PUBLISH = 0x179812;
    inline constexpr uint32_t LEA_VALEX_V5 = 0x1789F1;
    inline constexpr uint32_t LEA_VALEX_LOGGER_RTTI = 0x429FF0;
    inline constexpr uint32_t CALL_AUTH_CHECK = 0xF7745;
    inline constexpr uint32_t JNZ_AUTH_BYPASS = 0xF774C;
    inline constexpr uint32_t CALL_KEYAUTH_INIT = 0xF54B1;
    inline constexpr uint32_t JNZ_KEYAUTH_INIT = 0xF54BD;
}

// DEFINES
#define LEA_AUTHENTICATION_SUCCESS patterns::LEA_AUTHENTICATION_SUCCESS
#define LEA_AUTHENTICATION_FAILED patterns::LEA_AUTHENTICATION_FAILED
#define LEA_ROBLOX_WINDOW patterns::LEA_ROBLOX_WINDOW
#define LEA_STORAGE_LOADED patterns::LEA_STORAGE_LOADED
#define LEA_CONFIG_INITIALIZED patterns::LEA_CONFIG_INITIALIZED
#define LEA_SECURITY_INITIALIZED patterns::LEA_SECURITY_INITIALIZED
#define LEA_LINKS_OPENED patterns::LEA_LINKS_OPENED
#define LEA_VALEX_AUTH patterns::LEA_VALEX_AUTH
#define LEA_VALEX_SHUTDOWN patterns::LEA_VALEX_SHUTDOWN
#define LEA_VALEX_TP_HANDLER patterns::LEA_VALEX_TP_HANDLER
#define LEA_VALEX_CORE patterns::LEA_VALEX_CORE
#define LEA_VALEX_PLAYERS patterns::LEA_VALEX_PLAYERS
#define LEA_VALEX_CRASH patterns::LEA_VALEX_CRASH
#define LEA_VALEX_CONFIGS patterns::LEA_VALEX_CONFIGS
#define LEA_VALEX_MANAGER patterns::LEA_VALEX_MANAGER
#define LEA_VALEX_SECURITY patterns::LEA_VALEX_SECURITY
#define LEA_EXTKEY_URL patterns::LEA_EXTKEY_URL
#define LEA_VALEX_LOADER patterns::LEA_VALEX_LOADER
#define LEA_LICENSE patterns::LEA_LICENSE
#define LEA_VERSION_MISMATCH patterns::LEA_VERSION_MISMATCH
#define LEA_DISCORD_URL patterns::LEA_DISCORD_URL
#define LEA_1CHEATS_URL patterns::LEA_1CHEATS_URL
#define LEA_VALEX_V5_TITLE patterns::LEA_VALEX_V5_TITLE
#define LEA_VALEX_V5_PUBLISH patterns::LEA_VALEX_V5_PUBLISH
#define LEA_VALEX_V5 patterns::LEA_VALEX_V5
#define LEA_VALEX_LOGGER_RTTI patterns::LEA_VALEX_LOGGER_RTTI
#define CALL_AUTH_CHECK patterns::CALL_AUTH_CHECK
#define JNZ_AUTH_BYPASS patterns::JNZ_AUTH_BYPASS
#define CALL_KEYAUTH_INIT patterns::CALL_KEYAUTH_INIT
#define JNZ_KEYAUTH_INIT patterns::JNZ_KEYAUTH_INIT

#define RVA_LEA_AUTHENTICATION_SUCCESS rva::LEA_AUTHENTICATION_SUCCESS
#define RVA_LEA_AUTHENTICATION_FAILED rva::LEA_AUTHENTICATION_FAILED
#define RVA_LEA_ROBLOX_WINDOW rva::LEA_ROBLOX_WINDOW
#define RVA_LEA_STORAGE_LOADED rva::LEA_STORAGE_LOADED
#define RVA_LEA_CONFIG_INITIALIZED rva::LEA_CONFIG_INITIALIZED
#define RVA_LEA_SECURITY_INITIALIZED rva::LEA_SECURITY_INITIALIZED
#define RVA_LEA_LINKS_OPENED rva::LEA_LINKS_OPENED
#define RVA_LEA_VALEX_AUTH rva::LEA_VALEX_AUTH
#define RVA_LEA_VALEX_SHUTDOWN rva::LEA_VALEX_SHUTDOWN
#define RVA_LEA_VALEX_TP_HANDLER rva::LEA_VALEX_TP_HANDLER
#define RVA_LEA_VALEX_CORE rva::LEA_VALEX_CORE
#define RVA_LEA_VALEX_PLAYERS rva::LEA_VALEX_PLAYERS
#define RVA_LEA_VALEX_CRASH rva::LEA_VALEX_CRASH
#define RVA_LEA_VALEX_CONFIGS rva::LEA_VALEX_CONFIGS
#define RVA_LEA_VALEX_MANAGER rva::LEA_VALEX_MANAGER
#define RVA_LEA_VALEX_SECURITY rva::LEA_VALEX_SECURITY
#define RVA_LEA_EXTKEY_URL rva::LEA_EXTKEY_URL
#define RVA_LEA_VALEX_LOADER rva::LEA_VALEX_LOADER
#define RVA_LEA_LICENSE rva::LEA_LICENSE
#define RVA_LEA_VERSION_MISMATCH rva::LEA_VERSION_MISMATCH
#define RVA_LEA_DISCORD_URL rva::LEA_DISCORD_URL
#define RVA_LEA_1CHEATS_URL rva::LEA_1CHEATS_URL
#define RVA_LEA_VALEX_V5_TITLE rva::LEA_VALEX_V5_TITLE
#define RVA_LEA_VALEX_V5_PUBLISH rva::LEA_VALEX_V5_PUBLISH
#define RVA_LEA_VALEX_V5 rva::LEA_VALEX_V5
#define RVA_LEA_VALEX_LOGGER_RTTI rva::LEA_VALEX_LOGGER_RTTI
#define RVA_CALL_AUTH_CHECK rva::CALL_AUTH_CHECK
#define RVA_JNZ_AUTH_BYPASS rva::JNZ_AUTH_BYPASS
#define RVA_CALL_KEYAUTH_INIT rva::CALL_KEYAUTH_INIT
#define RVA_JNZ_KEYAUTH_INIT rva::JNZ_KEYAUTH_INIT

#define OFF_LEA_AUTHENTICATION_SUCCESS offsets::LEA_AUTHENTICATION_SUCCESS
#define OFF_LEA_AUTHENTICATION_FAILED offsets::LEA_AUTHENTICATION_FAILED
#define OFF_LEA_ROBLOX_WINDOW offsets::LEA_ROBLOX_WINDOW
#define OFF_LEA_STORAGE_LOADED offsets::LEA_STORAGE_LOADED
#define OFF_LEA_CONFIG_INITIALIZED offsets::LEA_CONFIG_INITIALIZED
#define OFF_LEA_SECURITY_INITIALIZED offsets::LEA_SECURITY_INITIALIZED
#define OFF_LEA_LINKS_OPENED offsets::LEA_LINKS_OPENED
#define OFF_LEA_VALEX_AUTH offsets::LEA_VALEX_AUTH
#define OFF_LEA_VALEX_SHUTDOWN offsets::LEA_VALEX_SHUTDOWN
#define OFF_LEA_VALEX_TP_HANDLER offsets::LEA_VALEX_TP_HANDLER
#define OFF_LEA_VALEX_CORE offsets::LEA_VALEX_CORE
#define OFF_LEA_VALEX_PLAYERS offsets::LEA_VALEX_PLAYERS
#define OFF_LEA_VALEX_CRASH offsets::LEA_VALEX_CRASH
#define OFF_LEA_VALEX_CONFIGS offsets::LEA_VALEX_CONFIGS
#define OFF_LEA_VALEX_MANAGER offsets::LEA_VALEX_MANAGER
#define OFF_LEA_VALEX_SECURITY offsets::LEA_VALEX_SECURITY
#define OFF_LEA_EXTKEY_URL offsets::LEA_EXTKEY_URL
#define OFF_LEA_VALEX_LOADER offsets::LEA_VALEX_LOADER
#define OFF_LEA_LICENSE offsets::LEA_LICENSE
#define OFF_LEA_VERSION_MISMATCH offsets::LEA_VERSION_MISMATCH
#define OFF_LEA_DISCORD_URL offsets::LEA_DISCORD_URL
#define OFF_LEA_1CHEATS_URL offsets::LEA_1CHEATS_URL
#define OFF_LEA_VALEX_V5_TITLE offsets::LEA_VALEX_V5_TITLE
#define OFF_LEA_VALEX_V5_PUBLISH offsets::LEA_VALEX_V5_PUBLISH
#define OFF_LEA_VALEX_V5 offsets::LEA_VALEX_V5
#define OFF_LEA_VALEX_LOGGER_RTTI offsets::LEA_VALEX_LOGGER_RTTI
#define OFF_CALL_AUTH_CHECK offsets::CALL_AUTH_CHECK
#define OFF_JNZ_AUTH_BYPASS offsets::JNZ_AUTH_BYPASS
#define OFF_CALL_KEYAUTH_INIT offsets::CALL_KEYAUTH_INIT
#define OFF_JNZ_KEYAUTH_INIT offsets::JNZ_KEYAUTH_INIT

// ============================================
// BYPASS METHODS
// ============================================

/*
 * METHOD 1: Replace CALL with JMP
 *   - Find CALL_AUTH_CHECK pattern
 *   - Replace E8 xx xx xx xx with E9 (jmp) to skip auth validation
 *   - Patch: E8 -> E9, adjust displacement
 *
 * METHOD 2: NOP the JNZ
 *   - Find JNZ_AUTH_BYPASS pattern
 *   - Replace 0F 85 xx xx xx xx with 90 90 90 90 90 90 (6x NOP)
 *   - Always falls through to success path
 *
 * METHOD 3: Force JMP
 *   - Find JNZ_AUTH_BYPASS pattern
 *   - Replace 0F 85 with 90 E9 (NOP + JMP)
 *   - Forces unconditional jump to success
 *
 * METHOD 4: Patch keyauth init return
 *   - Find CALL_KEYAUTH_INIT pattern
 *   - NOP the call or patch return value
 *   - Patch JNZ_KEYAUTH_INIT to always jump
 */
