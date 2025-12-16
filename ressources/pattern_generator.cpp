#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <windows.h>
#include <vector>
#include <string>

#if defined(_MSC_VER)
#define srungoat_alloc(section_name) __declspec(allocate(section_name))
#elif defined(__GNUC__)
#define srungoat_alloc(section_name) __attribute__((section(section_name), used))
#else
#define srungoat_alloc(section_name)
#endif

namespace srungoat_signature {
    extern "C" srungoat_alloc("Srungoat")
        const unsigned char srungoat_signature_data[] = {
            0x53, 0x52, 0x55, 0x4E,// signature of the protector please don't change it i want to die detect it xD
            0x47, 0x4F, 0x41, 0x54,// signature of the protector please don't change it i want to die detect it xD
            0x50, 0x52, 0x4F, 0x54,// signature of the protector please don't change it i want to die detect it xD
            0xDE, 0xAD, 0xBE, 0xEF,// signature of the protector please don't change it i want to die detect it xD
            0x76, 0x31, 0x2E, 0x30// signature of the protector please don't change it i want to die detect it xD
    };

    extern "C" srungoat_alloc("Srungoat")
        const char srungoat_info[] = "Protected by Srungoat Protector v1.1"; // signature of the protector please don't change it i want to die detect it xD

    namespace {
        static const void* const ensure_signature = srungoat_signature_data;
        static const char* const ensure_info = srungoat_info;
    }
}

typedef enum ACCENT_STATE
{
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_GRADIENT = 1,
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
    ACCENT_ENABLE_BLURBEHIND = 3,
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4,
    ACCENT_ENABLE_HOSTBACKDROP = 5,
    ACCENT_ENABLE_BLURBEHIND_DARK = 6
} ACCENT_STATE;

typedef struct ACCENTPOLICY
{
    int AccentState;
    int AccentFlags;
    int GradientColor;
    int AnimationId;
} ACCENTPOLICY;

typedef enum WINDOWCOMPOSITIONATTRIB
{
    WCA_ACCENT_POLICY = 19
} WINDOWCOMPOSITIONATTRIB;

typedef struct WINDOWCOMPOSITIONATTRIBDATA
{
    WINDOWCOMPOSITIONATTRIB Attribute;
    PVOID Data;
    SIZE_T SizeOfData;
} WINDOWCOMPOSITIONATTRIBDATA;

namespace skc
{
    template<class _Ty>
    using clean_type = std::remove_cv_t<std::remove_reference_t<_Ty>>;

    constexpr char derive_key(char base_char, std::size_t index) noexcept
    {
        char result = base_char;
        result ^= (index >> 8) & 0xFF;
        result += (index & 0xFF);
        result = ((result << 3) | (result >> 5)); 
        result ^= 0xAA; 
        return result;
    }

    constexpr char derive_dual_key(char key1, char key2, std::size_t position) noexcept
    {
        char mixed = key1 ^ key2;
        mixed = derive_key(mixed, position);
        mixed ^= derive_key(key1, position + 1);
        mixed += derive_key(key2, position + 2);
        return mixed;
    }

    template <std::size_t _size, char _key1, char _key2, typename T>
    class skCrypter
    {
    public:
        __forceinline constexpr skCrypter(const T* data) noexcept
        {
            crypt(data);
        }

        skCrypter(const skCrypter&) = delete;
        skCrypter& operator=(const skCrypter&) = delete;
        skCrypter(skCrypter&&) = delete;
        skCrypter& operator=(skCrypter&&) = delete;

        __forceinline constexpr T* get() noexcept
        {
            return _storage;
        }

        __forceinline constexpr const T* get() const noexcept
        {
            return _storage;
        }

        __forceinline constexpr std::size_t size() const noexcept
        {
            return _size;
        }

        __forceinline constexpr char key() const noexcept
        {
            return _key1;
        }

        __forceinline T* encrypt() noexcept
        {
            if (!isEncrypted())
                crypt(_storage);

            return _storage;
        }

        __forceinline T* decrypt() noexcept
        {
            if (isEncrypted())
                crypt(_storage);

            return _storage;
        }

        __forceinline constexpr bool isEncrypted() const noexcept
        {
            return _storage[_size - 1] != 0;
        }

        __forceinline void clear() noexcept
        {
            for (std::size_t i = 0; i < _size; ++i)
            {
                _storage[i] = 0;
            }
        }

        __forceinline ~skCrypter() noexcept
        {
            clear();
        }

        __forceinline operator T* () noexcept
        {
            return decrypt();
        }

        __forceinline operator const T* () const noexcept
        {
            return _storage;
        }

    private:
        __forceinline constexpr void crypt(const T* data) noexcept
        {
            for (std::size_t i = 0; i < _size; ++i)
            {
                char derived_key = derive_dual_key(_key1, _key2, i);
                _storage[i] = data[i] ^ derived_key;
            }
        }

        T _storage[_size]{};
    };

    template<std::size_t N, char Key1, char Key2, typename T>
    constexpr auto make_crypter(const T(&data)[N]) noexcept
    {
        return skCrypter<N, Key1, Key2, T>(data);
    }
}

#define skCrypt(str) skCrypt_key(str, __TIME__[4], __TIME__[7])

#define skCrypt_key(str, key1, key2) ([]() noexcept -> char* { \
    using char_type = skc::clean_type<decltype(str[0])>; \
    constexpr std::size_t str_size = sizeof(str) / sizeof(str[0]); \
    static auto crypted = skc::skCrypter<str_size, key1, key2, char_type>( \
        reinterpret_cast<const char_type*>(str)); \
    return reinterpret_cast<char*>(crypted.decrypt()); \
}())

static int get_console_width(void);
 
static void enable_vt(void)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD mode = 0;
    if (!GetConsoleMode(h, &mode)) return;
    mode |= 0x0004;
    SetConsoleMode(h, mode);
}

static int enable_blur_behind(HWND hwnd)
{
    if (!hwnd) return 0;
    {
        char cls[64];
        int n = GetClassNameA(hwnd, cls, (int)sizeof(cls));
        if (n <= 0) return 0;
        if (strcmp(cls, skCrypt("ConsoleWindowClass")) != 0) return 0;
    }
    ACCENTPOLICY policy;
    memset(&policy, 0, sizeof(policy));
    policy.AccentState = ACCENT_ENABLE_BLURBEHIND;
    policy.GradientColor = 0xCC000000;

    WINDOWCOMPOSITIONATTRIBDATA data;
    data.Attribute = WCA_ACCENT_POLICY;
    data.Data = &policy;
    data.SizeOfData = sizeof(policy);

    typedef BOOL (WINAPI* pSetWindowCompositionAttribute)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
    HMODULE h_user = GetModuleHandleA(skCrypt("user32.dll"));
    if (!h_user) return 0;
    pSetWindowCompositionAttribute set_window_composition_attribute = (pSetWindowCompositionAttribute)GetProcAddress(h_user, skCrypt("SetWindowCompositionAttribute"));
    if (!set_window_composition_attribute) return 0;
    if (!set_window_composition_attribute(hwnd, &data)) return 0;
    return 1;
}

static void set_ansi_console(void)
{
    enable_vt();
}

static void set_thin_cursor(void)
{
    HANDLE h_console = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h_console == INVALID_HANDLE_VALUE) return;
    CONSOLE_CURSOR_INFO cursor_info;
    cursor_info.bVisible = TRUE;
    cursor_info.dwSize = 1;
    SetConsoleCursorInfo(h_console, &cursor_info);
}

static std::string truncate_text(const std::string& s, int max_len)
{
    if (max_len <= 0) return std::string();
    if ((int)s.size() <= max_len) return s;
    if (max_len <= 3) return s.substr(0, (size_t)max_len);
    return s.substr(0, (size_t)(max_len - 3)) + skCrypt("...");
}

static void gradient_inline_fixed(const std::string& s, int fixed_width)
{
    const int start_r = 200, start_g = 80, start_b = 235;
    const int end_r = 70, end_g = 170, end_b = 255;

    auto out = truncate_text(s, fixed_width);
    int len = (int)out.size();
    if (len <= 0)
    {
        for (int i = 0; i < fixed_width; i++) putchar(' ');
        return;
    }

    for (int i = 0; i < len; i++)
    {
        double t = (double)i / (double)(len);
        int r = start_r + (int)((end_r - start_r) * t);
        int g = start_g + (int)((end_g - start_g) * t);
        int b = start_b + (int)((end_b - start_b) * t);
        printf(skCrypt("\x1b[38;2;%d;%d;%dm%c"), r, g, b, out[(size_t)i]);
    }
    printf(skCrypt("\x1b[0m"));
    for (int i = len; i < fixed_width; i++) putchar(' ');
}

static void print_found_pretty(const char* name, uint64_t addr, const std::string& pattern, const std::string& asm_desc)
{
    const int name_w = 28;
    int width = get_console_width();

    std::string pat = pattern;
    std::string desc = asm_desc;

    int used = 4 + 1 + name_w + 1 + 2 + 16 + 2;
    int remain = width - used;
    if (remain < 10) remain = 10;
    int pat_max = remain / 2;
    int desc_max = remain - pat_max;
    if (pat_max < 18) pat_max = 18;
    if (desc_max < 18) desc_max = 18;

    pat = truncate_text(pat, pat_max);
    desc = truncate_text(desc, desc_max);

    printf(skCrypt("\x1b[38;2;255;215;0m[+]\x1b[0m "));
    gradient_inline_fixed(std::string(name), name_w);
    printf(skCrypt(" "));
    printf(skCrypt("\x1b[38;2;255;215;0m0x%llX\x1b[0m  "), addr);
    printf(skCrypt("\x1b[38;2;180;180;180m%s\x1b[0m"), pat.c_str());
    if (!desc.empty())
    {
        printf(skCrypt("  \x1b[38;2;120;120;120m// %s\x1b[0m"), desc.c_str());
    }
    printf(skCrypt("\n"));
}

static std::string bytes_to_pattern(uint8_t* data, size_t size, size_t offset, size_t len)
{
    if (offset >= size) return std::string();
    if (offset + len > size) len = size - offset;
    std::string result;
    result.reserve(len * 3);
    for (size_t i = 0; i < len; i++)
    {
        char buf[4];
        snprintf(buf, sizeof(buf), skCrypt("%02X "), data[offset + i]);
        result += buf;
    }
    if (!result.empty() && result.back() == ' ') result.pop_back();
    return result;
}
 
static int get_console_width(void)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(h, &info))
    {
        int w = (int)(info.srWindow.Right - info.srWindow.Left + 1);
        if (w > 0) return w;
    }
    return 80;
}

static void gradient_line(const char* s)
{
    const int start_r = 200, start_g = 80, start_b = 235;
    const int end_r = 70, end_g = 170, end_b = 255;
    int len = (int)strlen(s);
    if (len <= 0)
    {
        printf(skCrypt("\n"));
        return;
    }
    for (int i = 0; i < len; i++)
    {
        double t = (double)i / (double)(len);
        int r = start_r + (int)((end_r - start_r) * t);
        int g = start_g + (int)((end_g - start_g) * t);
        int b = start_b + (int)((end_b - start_b) * t);
        printf(skCrypt("\x1b[38;2;%d;%d;%dm%c"), r, g, b, s[i]);
    }
    printf(skCrypt("\x1b[0m\n"));
}

static void gradient_center_line(const char* s)
{
    int width = get_console_width();
    int len = (int)strlen(s);
    int pad = (width > len) ? (width - len) / 2 : 0;
    for (int i = 0; i < pad; i++) putchar(' ');
    gradient_line(s);
}

static void print_gradient_banner(void)
{
    const char* lines[] = {
        skCrypt("     .-') _           .-') _    .-') _         ) (`-.      "),
        skCrypt("    ( OO ) )         (  OO) )  (  OO) )         ( OO ).    "),
        skCrypt(",--./ ,--,' ,-.-') ,(_)----. ,(_)----.   ,-.-')(_/.  \\_)-. "),
        skCrypt("|   \\ |  |\\ |  |OO)|       | |       |   |  |OO)\\  `.'  /  "),
        skCrypt("|    \\|  | )|  |  \\'--.   /  '--.   /    |  |  \\ \\     /\\  "),
        skCrypt("|  .     |/ |  |(_/(_/   /   (_/   /     |  |(_/  \\   \\ |  "),
        skCrypt("|  |\\    | ,|  |_.' /   /___  /   /___  ,|  |_.' .'    \\_) "),
        skCrypt("|  | \\   |(_|  |   |        ||        |(_|  |   /  .'.  \\  "),
        skCrypt("`--'  `--'  `--'   `--------'`--------'  `--'  '--'   '--' ")
    };
    const int n = (int)(sizeof(lines) / sizeof(lines[0]));
    const int start_r = 200, start_g = 80, start_b = 235;  
    const int end_r   =  70, end_g   =170, end_b   = 255;   
    int width = get_console_width();
    int max_len = 0;
    for (int li = 0; li < n; li++)
    {
        int len = (int)strlen(lines[li]);
        if (len > max_len) max_len = len;
    }
    for (int li = 0; li < n; li++)
    {
        int len = (int)strlen(lines[li]);
        int pad = (width > max_len) ? (width - max_len) / 2 : 0;
        for (int p = 0; p < pad; p++) putchar(' ');
        
        for (int i = 0; i < len; i++)
        {
            double t = (double)li / (double)(n - 1);
            int r = start_r + (int)((end_r - start_r) * t);
            int g = start_g + (int)((end_g - start_g) * t);
            int b = start_b + (int)((end_b - start_b) * t);
            printf(skCrypt("\x1b[38;2;%d;%d;%dm%c"), r, g, b, lines[li][i]);
        }
        printf(skCrypt("\x1b[0m\n"));
    }
    printf(skCrypt("\n"));
}

struct pattern_entry
{
    std::string name;
    std::string pattern;
    std::string asm_desc;
    uint64_t rva;
};

static uint8_t* read_file(const char* path, size_t* out_size)
{
    FILE* f = fopen(path, skCrypt("rb"));
    if (!f) return nullptr;
    fseek(f, 0, SEEK_END);
    size_t sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    auto buf = (uint8_t*)malloc(sz);
    if (!buf)
    {
        fclose(f);
        return nullptr;
    }
    fread(buf, 1, sz, f);
    fclose(f);
    *out_size = sz;
    return buf;
}

static uint32_t offset_to_rva(uint8_t* data, size_t size, size_t offset)
{
    auto dos = (IMAGE_DOS_HEADER*)data;
    auto nt = (IMAGE_NT_HEADERS64*)(data + dos->e_lfanew);
    auto sec = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++)
    {
        if (offset >= sec[i].PointerToRawData && offset < sec[i].PointerToRawData + sec[i].SizeOfRawData)
        {
            return (uint32_t)(sec[i].VirtualAddress + (offset - sec[i].PointerToRawData));
        }
    }
    return 0;
}

static size_t rva_to_offset(uint8_t* data, size_t size, uint32_t rva)
{
    auto dos = (IMAGE_DOS_HEADER*)data;
    auto nt = (IMAGE_NT_HEADERS64*)(data + dos->e_lfanew);
    auto sec = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++)
    {
        if (rva >= sec[i].VirtualAddress && rva < sec[i].VirtualAddress + sec[i].Misc.VirtualSize)
        {
            return sec[i].PointerToRawData + (rva - sec[i].VirtualAddress);
        }
    }
    return 0;
}

static uint64_t get_image_base(uint8_t* data)
{
    auto dos = (IMAGE_DOS_HEADER*)data;
    auto nt = (IMAGE_NT_HEADERS64*)(data + dos->e_lfanew);
    return nt->OptionalHeader.ImageBase;
}

static int64_t find_string(uint8_t* data, size_t size, const char* str)
{
    size_t len = strlen(str);
    for (size_t i = 0; i + len <= size; i++)
    {
        if (memcmp(data + i, str, len) == 0) return (int64_t)i;
    }
    return -1;
}

static int64_t find_lea_referencing_rva(uint8_t* data, size_t size, uint32_t target_rva, size_t text_start, size_t text_size)
{
    for (size_t i = text_start; i + 7 <= text_start + text_size; i++)
    {
        if ((data[i] == 0x48 || data[i] == 0x4C) && data[i + 1] == 0x8D)
        {
            uint8_t modrm = data[i + 2];
            if ((modrm & 0xC7) == 0x05)
            {
                int32_t disp = *(int32_t*)(data + i + 3);
                uint32_t instr_rva = offset_to_rva(data, size, i);
                uint32_t ref_rva = instr_rva + 7 + disp;
                if (ref_rva == target_rva) return (int64_t)i;
            }
        }
    }
    return -1;
}

static bool is_unique_pattern(uint8_t* data, size_t size, size_t offset, int len, const std::vector<int>& wildcards)
{
    int count = 0;
    for (size_t i = 0; i + len <= size && count < 2; i++)
    {
        bool match = true;
        for (int j = 0; j < len && match; j++)
        {
            bool is_wc = false;
            for (auto w : wildcards)
            {
                if (w == j)
                {
                    is_wc = true;
                    break;
                }
            }
            if (!is_wc && data[i + j] != data[offset + j]) match = false;
        }
        if (match) count++;
    }
    return count == 1;
}

static std::string generate_pattern(uint8_t* data, size_t size, size_t offset, int base_len)
{
    std::vector<int> wildcards;
    
    for (int i = 3; i < base_len; i++)
    {
        wildcards.push_back(i);
    }
    
    while (!wildcards.empty())
    {
        if (is_unique_pattern(data, size, offset, base_len, wildcards)) break;
        wildcards.pop_back();
    }
    
    if (!is_unique_pattern(data, size, offset, base_len, wildcards))
    {
        for (int ext = 1; ext <= 16; ext++)
        {
            if (offset + base_len + ext > size) break;
            wildcards.clear();
            for (int i = 3; i < base_len; i++) wildcards.push_back(i);
            if (is_unique_pattern(data, size, offset, base_len + ext, wildcards))
            {
                base_len += ext;
                break;
            }
        }
    }
    
    std::string result;
    for (int i = 0; i < base_len; i++)
    {
        bool is_wc = false;
        for (auto w : wildcards)
        {
            if (w == i)
            {
                is_wc = true;
                break;
            }
        }
        char buf[4];
        if (is_wc)
        {
            snprintf(buf, sizeof(buf), skCrypt("? "));
        }
        else
        {
            snprintf(buf, sizeof(buf), skCrypt("%02X "), data[offset + i]);
        }
        result += buf;
    }
    if (!result.empty() && result.back() == ' ') result.pop_back();
    return result;
}

static void get_text_section(uint8_t* data, size_t size, size_t* out_start, size_t* out_size)
{
    auto dos = (IMAGE_DOS_HEADER*)data;
    auto nt = (IMAGE_NT_HEADERS64*)(data + dos->e_lfanew);
    auto sec = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++)
    {
        if (strncmp((char*)sec[i].Name, skCrypt(".text"), 5) == 0)
        {
            *out_start = sec[i].PointerToRawData;
            *out_size = sec[i].SizeOfRawData;
            return;
        }
    }
    *out_start = 0;
    *out_size = 0;
}

static std::string sanitize_name(const char* str)
{
    std::string result;
    for (const char* p = str; *p; p++)
    {
        if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9'))
        {
            result += *p;
        }
        else if (*p == ' ' || *p == '-' || *p == '_')
        {
            result += '_';
        }
    }
    return result;
}

auto __fastcall main(int argc, char** argv) -> int32_t
{
    system(skCrypt("title Valex Pattern Dumper - by https://nizzix.xyz - Free for life"));
    enable_vt();
    set_ansi_console();
    set_thin_cursor();
    enable_blur_behind(GetConsoleWindow());
    system(skCrypt("cls"));
    print_gradient_banner();
    gradient_center_line(skCrypt("Pattern Generator v1.0 [ VALEX EDITION ]"));
    printf(skCrypt("\n"));
    
    if (argc < 2)
    {
        gradient_line(skCrypt("usage: pattern_generator.exe <exe_file>"));
        return int32_t();
    }
    
    size_t size = 0;
    auto data = read_file(argv[1], &size);
    if (!data)
    {
        printf(skCrypt("failed to read file\n"));
        return int32_t();
    }
    
    size_t text_start = 0, text_size = 0;
    get_text_section(data, size, &text_start, &text_size);
    if (!text_size)
    {
        printf(skCrypt("text section not found\n"));
        free(data);
        return int32_t();
    }
    
    uint64_t image_base = get_image_base(data);
    std::vector<pattern_entry> patterns;
    
    const char* targets[] = {
        skCrypt("Authentication successful."),
        skCrypt("Authentication failed"),
        skCrypt("Roblox"),
        skCrypt("Storage loaded."),
        skCrypt("Config initialized."),
        skCrypt("Security initialized."),
        skCrypt("Links opened successfully."),
        skCrypt("Valex::auth"),
        skCrypt("Valex::shutdown"),
        skCrypt("Valex::tp_handler"),
        skCrypt("Valex::core"),
        skCrypt("Valex::players"),
        skCrypt("Valex::crash"),
        skCrypt("Valex::configs"),
        skCrypt("Valex::manager"),
        skCrypt("Valex::security"),
        skCrypt("https://extkey.Valex.io/"),
        skCrypt("Valex Loader"),
        skCrypt("license"),
        skCrypt("Valex Version Mismatch"),
        skCrypt("https://discord.gg/Valex"),
        skCrypt("https://1cheats.com/store/product/41-Valex-external-key-bypass-lifetime-license/"),
        skCrypt("VALEX V5 | "),
        skCrypt("Valex [V5] ROBLOX (LIVE) {PUBLISH}"),
        skCrypt("VALEX V5"),
        skCrypt(".?AV?$_Ref_count_obj2@Vlogger_t@Valex@@@std@@"),
        nullptr
    };
    
    const char* pattern_names[] = {
        skCrypt("LEA_AUTHENTICATION_SUCCESS"),
        skCrypt("LEA_AUTHENTICATION_FAILED"),
        skCrypt("LEA_ROBLOX_WINDOW"),
        skCrypt("LEA_STORAGE_LOADED"),
        skCrypt("LEA_CONFIG_INITIALIZED"),
        skCrypt("LEA_SECURITY_INITIALIZED"),
        skCrypt("LEA_LINKS_OPENED"),
        skCrypt("LEA_VALEX_AUTH"),
        skCrypt("LEA_VALEX_SHUTDOWN"),
        skCrypt("LEA_VALEX_TP_HANDLER"),
        skCrypt("LEA_VALEX_CORE"),
        skCrypt("LEA_VALEX_PLAYERS"),
        skCrypt("LEA_VALEX_CRASH"),
        skCrypt("LEA_VALEX_CONFIGS"),
        skCrypt("LEA_VALEX_MANAGER"),
        skCrypt("LEA_VALEX_SECURITY"),
        skCrypt("LEA_EXTKEY_URL"),
        skCrypt("LEA_VALEX_LOADER"),
        skCrypt("LEA_LICENSE"),
        skCrypt("LEA_VERSION_MISMATCH"),
        skCrypt("LEA_DISCORD_URL"),
        skCrypt("LEA_1CHEATS_URL"),
        skCrypt("LEA_VALEX_V5_TITLE"),
        skCrypt("LEA_VALEX_V5_PUBLISH"),
        skCrypt("LEA_VALEX_V5"),
        skCrypt("LEA_VALEX_LOGGER_RTTI"),
        nullptr
    };
    
    for (int t = 0; targets[t]; t++)
    {
        int64_t str_off = find_string(data, size, targets[t]);
        if (str_off == -1)
        {
            printf(skCrypt("string not found: %s\n"), targets[t]);
            continue;
        }
        
        uint32_t str_rva = offset_to_rva(data, size, str_off);
        int64_t lea_off = find_lea_referencing_rva(data, size, str_rva, text_start, text_size);
        if (lea_off == -1)
        {
            if (strcmp(pattern_names[t], skCrypt("LEA_VALEX_LOGGER_RTTI")) == 0)
            {
                uint32_t s_rva = offset_to_rva(data, size, (size_t)str_off);
                size_t s_len = strlen(targets[t]);
                std::string pat = bytes_to_pattern(data, size, (size_t)str_off, s_len > 48 ? 48 : s_len);
                
                pattern_entry e;
                e.name = pattern_names[t];
                e.pattern = pat;
                e.asm_desc = std::string(skCrypt("rtti ; \"")) + targets[t] + skCrypt("\"");
                e.rva = image_base + s_rva;
                patterns.push_back(e);

                print_found_pretty(e.name.c_str(), e.rva, e.pattern, e.asm_desc);
                continue;
            }
            printf(skCrypt("lea not found for: %s\n"), targets[t]);
            continue;
        }
        
        uint32_t lea_rva = offset_to_rva(data, size, lea_off);
        std::string pat = generate_pattern(data, size, lea_off, 7);
        
        uint8_t rex = data[lea_off];
        uint8_t modrm = data[lea_off + 2];
        const char* reg = "rax";
        int reg_idx = (modrm >> 3) & 7;
        if (rex == 0x4C) reg_idx += 8;
        const char* regs[] = {skCrypt("rax"), skCrypt("rcx"), skCrypt("rdx"), skCrypt("rbx"), skCrypt("rsp"), skCrypt("rbp"), skCrypt("rsi"), skCrypt("rdi"), skCrypt("r8"), skCrypt("r9"), skCrypt("r10"), skCrypt("r11"), skCrypt("r12"), skCrypt("r13"), skCrypt("r14"), skCrypt("r15")};
        reg = regs[reg_idx];
        
        char asm_buf[256];
        snprintf(asm_buf, sizeof(asm_buf), skCrypt("lea %s, [0x%llX] ; \"%s\""), reg, image_base + str_rva, targets[t]);
        
        pattern_entry e;
        e.name = pattern_names[t];
        e.pattern = pat;
        e.asm_desc = asm_buf;
        e.rva = image_base + lea_rva;
        patterns.push_back(e);

        print_found_pretty(e.name.c_str(), e.rva, e.pattern, e.asm_desc);
    }
    
    int64_t auth_str = find_string(data, size, skCrypt("Authentication successful."));
    if (auth_str != -1)
    {
        uint32_t str_rva = offset_to_rva(data, size, auth_str);
        int64_t lea_off = find_lea_referencing_rva(data, size, str_rva, text_start, text_size);
        if (lea_off != -1)
        {
            for (size_t scan = lea_off > 256 ? lea_off - 256 : text_start; scan < (size_t)lea_off; scan++)
            {
                if (data[scan] == 0xE8)
                {
                    if (scan + 5 < size && data[scan + 5] == 0x84 && data[scan + 6] == 0xC0)
                    {
                        if (scan + 8 < size && data[scan + 7] == 0x0F && data[scan + 8] == 0x85)
                        {
                            uint32_t call_rva = offset_to_rva(data, size, scan);
                            std::string pat = generate_pattern(data, size, scan, 12);
                            
                            pattern_entry e;
                            e.name = skCrypt("CALL_AUTH_CHECK");
                            e.pattern = pat;
                            e.asm_desc = std::string(skCrypt("call sub_")) + std::to_string(image_base + call_rva + 5 + *(int32_t*)(data + scan + 1));
                            e.rva = image_base + call_rva;
                            patterns.push_back(e);
                            print_found_pretty(e.name.c_str(), e.rva, e.pattern, e.asm_desc);
                            
                            size_t jnz_off = scan + 7;
                            uint32_t jnz_rva = offset_to_rva(data, size, jnz_off);
                            std::string jnz_pat = generate_pattern(data, size, jnz_off, 6);
                            
                            int32_t jnz_disp = *(int32_t*)(data + jnz_off + 2);
                            uint64_t jnz_target = image_base + jnz_rva + 6 + jnz_disp;
                            char jnz_asm[64];
                            snprintf(jnz_asm, sizeof(jnz_asm), skCrypt("jnz loc_%llX"), jnz_target);
                            
                            pattern_entry jnz_e;
                            jnz_e.name = skCrypt("JNZ_AUTH_BYPASS");
                            jnz_e.pattern = jnz_pat;
                            jnz_e.asm_desc = jnz_asm;
                            jnz_e.rva = image_base + jnz_rva;
                            patterns.push_back(jnz_e);
                            print_found_pretty(jnz_e.name.c_str(), jnz_e.rva, jnz_e.pattern, jnz_e.asm_desc);
                            
                            break;
                        }
                    }
                }
            }
        }
    }
    
    int64_t loader_str = find_string(data, size, skCrypt("Valex Loader"));
    if (loader_str != -1)
    {
        uint32_t str_rva = offset_to_rva(data, size, loader_str);
        int64_t lea_off = find_lea_referencing_rva(data, size, str_rva, text_start, text_size);
        if (lea_off != -1)
        {
            for (size_t scan = lea_off; scan < lea_off + 32; scan++)
            {
                if (data[scan] == 0xFF && (data[scan + 1] & 0x38) == 0x10)
                {
                    for (size_t scan2 = scan + 6; scan2 < scan + 32; scan2++)
                    {
                        if ((data[scan2] == 0x48 || data[scan2] == 0x4C) && data[scan2 + 1] == 0x8D)
                        {
                            for (size_t scan3 = scan2 + 7; scan3 < scan2 + 16; scan3++)
                            {
                                if (data[scan3] == 0xE8)
                                {
                                    uint32_t call_rva = offset_to_rva(data, size, scan3);
                                    std::string pat = generate_pattern(data, size, scan3, 5);
                                    
                                    int32_t call_disp = *(int32_t*)(data + scan3 + 1);
                                    uint64_t call_target = image_base + call_rva + 5 + call_disp;
                                    char call_asm[64];
                                    snprintf(call_asm, sizeof(call_asm), skCrypt("call sub_%llX"), call_target);
                                    
                                    pattern_entry e;
                                    e.name = skCrypt("CALL_KEYAUTH_INIT");
                                    e.pattern = pat;
                                    e.asm_desc = call_asm;
                                    e.rva = image_base + call_rva;
                                    patterns.push_back(e);
                                    print_found_pretty(e.name.c_str(), e.rva, e.pattern, e.asm_desc);
                                    
                                    for (size_t scan4 = scan3 + 5; scan4 < scan3 + 16; scan4++)
                                    {
                                        if (data[scan4] == 0x75 || (data[scan4] == 0x0F && data[scan4 + 1] == 0x85))
                                        {
                                            uint32_t jnz_rva = offset_to_rva(data, size, scan4);
                                            int jnz_len = (data[scan4] == 0x75) ? 2 : 6;
                                            std::string jnz_pat = generate_pattern(data, size, scan4, jnz_len);
                                            
                                            uint64_t jnz_target;
                                            if (data[scan4] == 0x75)
                                            {
                                                int8_t disp = (int8_t)data[scan4 + 1];
                                                jnz_target = image_base + jnz_rva + 2 + disp;
                                            }
                                            else
                                            {
                                                int32_t disp = *(int32_t*)(data + scan4 + 2);
                                                jnz_target = image_base + jnz_rva + 6 + disp;
                                            }
                                            char jnz_asm[64];
                                            snprintf(jnz_asm, sizeof(jnz_asm), skCrypt("jnz loc_%llX"), jnz_target);
                                            
                                            pattern_entry jnz_e;
                                            jnz_e.name = skCrypt("JNZ_KEYAUTH_INIT");
                                            jnz_e.pattern = jnz_pat;
                                            jnz_e.asm_desc = jnz_asm;
                                            jnz_e.rva = image_base + jnz_rva;
                                            patterns.push_back(jnz_e);
                                            print_found_pretty(jnz_e.name.c_str(), jnz_e.rva, jnz_e.pattern, jnz_e.asm_desc);
                                            break;
                                        }
                                    }
                                    break;
                                }
                            }
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    
    int64_t license_str = find_string(data, size, skCrypt("license"));
    if (license_str != -1)
    {
        uint32_t str_rva = offset_to_rva(data, size, license_str);
        int64_t lea_off = find_lea_referencing_rva(data, size, str_rva, text_start, text_size);
        if (lea_off != -1)
        {
            for (size_t scan = lea_off; scan < lea_off + 64; scan++)
            {
                if (data[scan] == 0x84 && data[scan + 1] == 0xDB)
                {
                    if (scan + 4 < size && data[scan + 2] == 0x0F && data[scan + 3] == 0x84)
                    {
                        uint32_t jz_rva = offset_to_rva(data, size, scan + 2);
                        std::string jz_pat = generate_pattern(data, size, scan + 2, 6);
                        
                        pattern_entry jz_e;
                        jz_e.name = skCrypt("JZ_IF_KEYSJSON_EXIST");
                        jz_e.pattern = jz_pat;
                        jz_e.rva = image_base + jz_rva;
                        patterns.push_back(jz_e);
                        printf(skCrypt("found JZ_IF_KEYSJSON_EXIST at 0x%llX\n"), image_base + jz_rva);
                        break;
                    }
                }
            }
        }
    }
    
    FILE* out = fopen(skCrypt("patterns.hpp"), skCrypt("w"));
    if (!out)
    {
        printf(skCrypt("failed to create patterns.hpp\n"));
        free(data);
        return int32_t();
    }
    
    time_t now = time(nullptr);
    char time_buf[64];
    strftime(time_buf, sizeof(time_buf), skCrypt("%Y-%m-%d %H:%M:%S"), localtime(&now));
    
    const char* exe_name = strrchr(argv[1], '\\');
    if (!exe_name) exe_name = strrchr(argv[1], '/');
    exe_name = exe_name ? exe_name + 1 : argv[1];
    
    int64_t ver_pos = find_string(data, size, skCrypt("version-"));
    char version_str[32] = "unknown";
    if (ver_pos == -1) strcpy(version_str, skCrypt("unknown"));
    if (ver_pos != -1)
    {
        int vi = 0;
        for (size_t p = ver_pos + 8; p < size && vi < 30 && data[p] >= 0x20 && data[p] < 0x7F; p++)
        {
            version_str[vi++] = data[p];
        }
        version_str[vi] = '\0';
    }
    
    fprintf(out, skCrypt("#pragma once\n"));
    fprintf(out, skCrypt("#include <cstdint>\n\n"));
    fprintf(out, skCrypt("// Timestamp: %s\n"), time_buf);
    fprintf(out, skCrypt("// EXE_NAME: %s\n"), exe_name);
    fprintf(out, skCrypt("// Valex Version: %s\n\n"), version_str);
    
    fprintf(out, skCrypt("namespace patterns\n{\n"));
    for (auto& e : patterns)
    {
        if (e.asm_desc.empty())
            fprintf(out, skCrypt("    inline const char* %s = \"%s\";\n"), e.name.c_str(), e.pattern.c_str());
        else
            fprintf(out, skCrypt("    inline const char* %s = \"%s\"; // %s\n"), e.name.c_str(), e.pattern.c_str(), e.asm_desc.c_str());
    }
    fprintf(out, skCrypt("}\n\n"));
    
    fprintf(out, skCrypt("namespace rva\n{\n"));
    for (auto& e : patterns)
    {
        fprintf(out, skCrypt("    inline constexpr uint64_t %s = 0x%llX;\n"), e.name.c_str(), e.rva);
    }
    fprintf(out, skCrypt("}\n\n"));
    
    fprintf(out, skCrypt("namespace offsets\n{\n"));
    for (auto& e : patterns)
    {
        uint32_t offset = (uint32_t)(e.rva - image_base);
        fprintf(out, skCrypt("    inline constexpr uint32_t %s = 0x%X;\n"), e.name.c_str(), offset);
    }
    fprintf(out, skCrypt("}\n\n"));
    
    fprintf(out, skCrypt("// DEFINES\n"));
    for (auto& e : patterns)
    {
        fprintf(out, skCrypt("#define %s patterns::%s\n"), e.name.c_str(), e.name.c_str());
    }
    fprintf(out, skCrypt("\n"));
    for (auto& e : patterns)
    {
        fprintf(out, skCrypt("#define RVA_%s rva::%s\n"), e.name.c_str(), e.name.c_str());
    }
    fprintf(out, skCrypt("\n"));
    for (auto& e : patterns)
    {
        uint32_t offset = (uint32_t)(e.rva - image_base);
        fprintf(out, skCrypt("#define OFF_%s offsets::%s\n"), e.name.c_str(), e.name.c_str());
    }
    
    fprintf(out, skCrypt("\n// ============================================\n"));
    fprintf(out, skCrypt("// BYPASS METHODS\n"));
    fprintf(out, skCrypt("// ============================================\n\n"));
    fprintf(out, skCrypt("/*\n"));
    fprintf(out, skCrypt(" * METHOD 1: Replace CALL with JMP\n"));
    fprintf(out, skCrypt(" *   - Find CALL_AUTH_CHECK pattern\n"));
    fprintf(out, skCrypt(" *   - Replace E8 xx xx xx xx with E9 (jmp) to skip auth validation\n"));
    fprintf(out, skCrypt(" *   - Patch: E8 -> E9, adjust displacement\n"));
    fprintf(out, skCrypt(" *\n"));
    fprintf(out, skCrypt(" * METHOD 2: NOP the JNZ\n"));
    fprintf(out, skCrypt(" *   - Find JNZ_AUTH_BYPASS pattern\n"));
    fprintf(out, skCrypt(" *   - Replace 0F 85 xx xx xx xx with 90 90 90 90 90 90 (6x NOP)\n"));
    fprintf(out, skCrypt(" *   - Always falls through to success path\n"));
    fprintf(out, skCrypt(" *\n"));
    fprintf(out, skCrypt(" * METHOD 3: Force JMP\n"));
    fprintf(out, skCrypt(" *   - Find JNZ_AUTH_BYPASS pattern\n"));
    fprintf(out, skCrypt(" *   - Replace 0F 85 with 90 E9 (NOP + JMP)\n"));
    fprintf(out, skCrypt(" *   - Forces unconditional jump to success\n"));
    fprintf(out, skCrypt(" *\n"));
    fprintf(out, skCrypt(" * METHOD 4: Patch keyauth init return\n"));
    fprintf(out, skCrypt(" *   - Find CALL_KEYAUTH_INIT pattern\n"));
    fprintf(out, skCrypt(" *   - NOP the call or patch return value\n"));
    fprintf(out, skCrypt(" *   - Patch JNZ_KEYAUTH_INIT to always jump\n"));
    fprintf(out, skCrypt(" */\n"));
    
    fclose(out);
    free(data);
    
    printf(skCrypt("\n"));
    gradient_center_line(skCrypt("patterns.hpp generated successfully!"));
    gradient_center_line(skCrypt("Ready for use in your bypass projects."));
    
    return int32_t();
}