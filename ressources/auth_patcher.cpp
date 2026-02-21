#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <type_traits>
#include <algorithm>
#include <cstddef>
#include <cmath>
#include <cstring>

#if defined(_MSC_VER)
#define srungoat_alloc(section_name) __declspec(allocate(section_name))
#elif defined(__GNUC__)
#define srungoat_alloc(section_name) __attribute__((section(section_name), used))
#else
#define srungoat_alloc(section_name)
#endif

static volatile int chaos_seed = 10003;

#define CAT_IMPL(a, b) a##b
#define CAT(a, b) CAT_IMPL(a, b)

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


#define AbTdhF(x) do { \
    volatile int _v1 = 0xDEADC0DE; \
    volatile int _v2 = 0xCAFEBABE; \
    volatile int _v3 = 0x1337BEEF; \
    volatile int _v4 = 0xFEEDFACE; \
    volatile int _v5 = 0xBAADF00D; \
    volatile int _v6 = 0xC0FFEE42; \
    volatile int _v7 = 0x8BADF00D; \
    volatile int _v8 = 0xDEFEC8ED; \
    \
    for (volatile int _layer = 0; _layer < 8; _layer++) { \
        for (volatile int _i = 0; _i < 64; _i++) { \
            switch ((_i ^ _layer) % 32) { \
                case 0: _v1 ^= (_i * 0x9E3779B9) + _layer; goto CAT(CAT(jmp_0_, x), __LINE__); \
                case 1: _v2 = (_v2 << 5) ^ (_v2 >> 27) ^ _i; goto CAT(CAT(jmp_1_, x), __LINE__); \
                case 2: _v3 += (_v1 ^ _v2) * 0x85EBCA6B; goto CAT(CAT(jmp_2_, x), __LINE__); \
                case 3: _v4 = (_v4 * 1664525U + 1013904223U) ^ _layer; goto CAT(CAT(jmp_3_, x), __LINE__); \
                case 4: _v5 ^= (_v3 << 13) ^ (_v3 >> 19); goto CAT(CAT(jmp_4_, x), __LINE__); \
                case 5: _v6 = (_v6 + _v5) * 0x27D4EB2D; goto CAT(CAT(jmp_5_, x), __LINE__); \
                case 6: _v7 = (_v7 ^ _v6) + (_i * 0x1337BEEF); goto CAT(CAT(jmp_6_, x), __LINE__); \
                case 7: _v8 ^= (_layer * _v7) >> 7; goto CAT(CAT(jmp_7_, x), __LINE__); \
                case 8: _v1 = (_v1 << 3) ^ (_v1 >> 29) ^ _v8; goto CAT(CAT(jmp_8_, x), __LINE__); \
                case 9: _v2 += (_v4 ^ _v8) * 0xC0FFEE; goto CAT(CAT(jmp_9_, x), __LINE__); \
                case 10: _v3 = ~_v3 ^ chaos_seed; goto CAT(CAT(jmp_10_, x), __LINE__); \
                case 11: _v4 ^= (_v1 ^ _v2 ^ _v3); goto CAT(CAT(jmp_11_, x), __LINE__); \
                case 12: _v5 = (_v5 * 0x41C64E6D + 0x3039) ^ _i; goto CAT(CAT(jmp_12_, x), __LINE__); \
                case 13: _v6 ^= (_v4 << 7) ^ (_v4 >> 25); goto CAT(CAT(jmp_13_, x), __LINE__); \
                case 14: _v7 = (_v7 + _v6) * 0x9E3779B1; goto CAT(CAT(jmp_14_, x), __LINE__); \
                case 15: _v8 = (_v8 ^ _v7) + (_layer * 0xBAADF00D); goto CAT(CAT(jmp_15_, x), __LINE__); \
                case 16: _v1 ^= (_i * _v8) >> 11; goto CAT(CAT(jmp_16_, x), __LINE__); \
                case 17: _v2 = (_v2 << 9) ^ (_v2 >> 23) ^ _v1; goto CAT(CAT(jmp_17_, x), __LINE__); \
                case 18: _v3 += (_v5 ^ _v1) * 0xDEADBEEF; goto CAT(CAT(jmp_18_, x), __LINE__); \
                case 19: _v4 = ~_v4 ^ (_layer * 0xFEEDFACE); goto CAT(CAT(jmp_19_, x), __LINE__); \
                case 20: _v5 ^= (_v2 ^ _v3 ^ _v4); goto CAT(CAT(jmp_20_, x), __LINE__); \
                case 21: _v6 = (_v6 * 0x343FD + 0x269EC3) ^ _i; goto CAT(CAT(jmp_21_, x), __LINE__); \
                case 22: _v7 ^= (_v5 << 11) ^ (_v5 >> 21); goto CAT(CAT(jmp_22_, x), __LINE__); \
                case 23: _v8 = (_v8 + _v7) * 0x41C64E6B; goto CAT(CAT(jmp_23_, x), __LINE__); \
                case 24: _v1 = (_v1 ^ _v8) + (_layer * 0x8BADF00D); goto CAT(CAT(jmp_24_, x), __LINE__); \
                case 25: _v2 ^= (_i * _v1) >> 13; goto CAT(CAT(jmp_25_, x), __LINE__); \
                case 26: _v3 = (_v3 << 7) ^ (_v3 >> 25) ^ _v2; goto CAT(CAT(jmp_26_, x), __LINE__); \
                case 27: _v4 += (_v6 ^ _v2) * 0xC0FFEE42; goto CAT(CAT(jmp_27_, x), __LINE__); \
                case 28: _v5 = ~_v5 ^ (_layer * 0xDEFEC8ED); goto CAT(CAT(jmp_28_, x), __LINE__); \
                case 29: _v6 ^= (_v3 ^ _v4 ^ _v5); goto CAT(CAT(jmp_29_, x), __LINE__); \
                case 30: _v7 = (_v7 * 0x19660D + 0x3C6EF35F) ^ _i; goto CAT(CAT(jmp_30_, x), __LINE__); \
                case 31: _v8 ^= (_v6 << 15) ^ (_v6 >> 17); goto CAT(CAT(jmp_31_, x), __LINE__); \
            } \
            CAT(CAT(jmp_0_, x), __LINE__): if (_i % 2) { _v1 += _v2; } else { _v1 ^= _v3; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_1_, x), __LINE__): if (_i % 3) { _v2 *= 0x9E37; } else { _v2 += _v4; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_2_, x), __LINE__): if (_i % 5) { _v3 ^= _v5; } else { _v3 -= _v6; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_3_, x), __LINE__): if (_i % 7) { _v4 += _v7; } else { _v4 ^= _v8; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_4_, x), __LINE__): if (_i % 11) { _v5 *= 0x1337; } else { _v5 += _v1; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_5_, x), __LINE__): if (_i % 13) { _v6 ^= _v2; } else { _v6 -= _v3; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_6_, x), __LINE__): if (_i % 17) { _v7 += _v4; } else { _v7 ^= _v5; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_7_, x), __LINE__): if (_i % 19) { _v8 *= 0xBEEF; } else { _v8 += _v6; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_8_, x), __LINE__): if (_i % 23) { _v1 ^= _v7; } else { _v1 -= _v8; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_9_, x), __LINE__): if (_i % 29) { _v2 += _v8; } else { _v2 ^= _v1; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_10_, x), __LINE__): if (_i % 31) { _v3 *= 0xCAFE; } else { _v3 += _v2; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_11_, x), __LINE__): if (_i % 37) { _v4 ^= _v3; } else { _v4 -= _v4; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_12_, x), __LINE__): if (_i % 41) { _v5 += _v5; } else { _v5 ^= _v6; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_13_, x), __LINE__): if (_i % 43) { _v6 *= 0xF00D; } else { _v6 += _v7; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_14_, x), __LINE__): if (_i % 47) { _v7 ^= _v8; } else { _v7 -= _v1; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_15_, x), __LINE__): if (_i % 53) { _v8 += _v2; } else { _v8 ^= _v3; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_16_, x), __LINE__): if (_i % 59) { _v1 *= 0xDEAD; } else { _v1 += _v4; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_17_, x), __LINE__): if (_i % 61) { _v2 ^= _v5; } else { _v2 -= _v6; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_18_, x), __LINE__): if (_layer % 2) { _v3 += _v7; } else { _v3 ^= _v8; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_19_, x), __LINE__): if (_layer % 3) { _v4 *= 0xBAAD; } else { _v4 += _v1; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_20_, x), __LINE__): if (_layer % 5) { _v5 ^= _v2; } else { _v5 -= _v3; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_21_, x), __LINE__): if (_layer % 7) { _v6 += _v4; } else { _v6 ^= _v5; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_22_, x), __LINE__): if (_layer % 11) { _v7 *= 0xFEED; } else { _v7 += _v6; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_23_, x), __LINE__): if (_layer % 13) { _v8 ^= _v7; } else { _v8 -= _v8; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_24_, x), __LINE__): if (_layer % 17) { _v1 += _v1; } else { _v1 ^= _v2; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_25_, x), __LINE__): if (_layer % 19) { _v2 *= 0xFACE; } else { _v2 += _v3; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_26_, x), __LINE__): if (_layer % 23) { _v3 ^= _v4; } else { _v3 -= _v5; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_27_, x), __LINE__): if (_layer % 29) { _v4 += _v6; } else { _v4 ^= _v7; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_28_, x), __LINE__): if (_layer % 31) { _v5 *= 0xC0DE; } else { _v5 += _v8; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_29_, x), __LINE__): if (_layer % 37) { _v6 ^= _v1; } else { _v6 -= _v2; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_30_, x), __LINE__): if (_layer % 41) { _v7 += _v3; } else { _v7 ^= _v4; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(jmp_31_, x), __LINE__): if (_layer % 43) { _v8 *= 0xED; } else { _v8 += _v5; } goto CAT(CAT(cont_, x), __LINE__); \
            CAT(CAT(cont_, x), __LINE__): chaos_seed ^= (_v1 ^ _v2 ^ _v3 ^ _v4 ^ _v5 ^ _v6 ^ _v7 ^ _v8); \
        } \
    } \
    x; \
} while (0)

#define UltraJunk(x) do { \
    volatile unsigned int _s1 = 0x9E3779B9; \
    volatile unsigned int _s2 = 0xDA942042; \
    volatile unsigned int _s3 = 0xE4DD58B5; \
    volatile unsigned int _s4 = 0xDEADBEEF; \
    volatile unsigned int _s5 = 0xFEEDFACE; \
    volatile unsigned int _s6 = 0xC0FFEE42; \
    volatile unsigned int _s7 = 0x8BADF00D; \
    volatile unsigned int _s8 = 0xDEFEC8ED; \
    volatile unsigned int _s9 = 0xABCDEF01; \
    volatile unsigned int _s10 = 0x12345678; \
    \
    for (volatile int _mega = 0; _mega < 16; _mega++) { \
        for (volatile int _a = 0; _a < 128; _a++) { \
            switch ((_a * _mega) % 64) { \
                case 0: _s1 = (_s1 * 1664525U + 1013904223U) ^ _a; goto CAT(ultra_0_, __COUNTER__); \
                case 1: _s2 ^= (_s1 << 13) ^ (_s1 >> 19); goto ultra_1; \
                case 2: _s3 = (_s3 + _s2) * 0x85EBCA6B; goto ultra_2; \
                case 3: _s4 = (_s4 ^ _s3) + (_a * 0x1337BEEF); goto ultra_3; \
                case 4: _s5 ^= (_mega * _s4) >> 7; goto ultra_4; \
                case 5: _s6 = (_s6 << 3) ^ (_s6 >> 29) ^ _s5; goto ultra_5; \
                case 6: _s7 += (_s1 ^ _s6) * 0x27D4EB2D; goto ultra_6; \
                case 7: _s8 = ~_s8 ^ chaos_seed; goto ultra_7; \
                case 8: _s9 ^= (_s7 ^ _s8 ^ _s1); goto ultra_8; \
                case 9: _s10 = (_s10 * 0x41C64E6D + 0x3039) ^ _a; goto ultra_9; \
                case 10: _s1 ^= (_s9 << 7) ^ (_s9 >> 25); goto ultra_10; \
                case 11: _s2 = (_s2 + _s10) * 0x9E3779B1; goto ultra_11; \
                case 12: _s3 = (_s3 ^ _s2) + (_mega * 0xBAADF00D); goto ultra_12; \
                case 13: _s4 ^= (_a * _s3) >> 11; goto ultra_13; \
                case 14: _s5 = (_s5 << 9) ^ (_s5 >> 23) ^ _s4; goto ultra_14; \
                case 15: _s6 += (_s10 ^ _s4) * 0xDEADBEEF; goto ultra_15; \
                case 16: _s7 = ~_s7 ^ (_mega * 0xFEEDFACE); goto ultra_16; \
                case 17: _s8 ^= (_s5 ^ _s6 ^ _s7); goto ultra_17; \
                case 18: _s9 = (_s9 * 0x343FD + 0x269EC3) ^ _a; goto ultra_18; \
                case 19: _s10 ^= (_s8 << 11) ^ (_s8 >> 21); goto ultra_19; \
                case 20: _s1 = (_s1 + _s9) * 0x41C64E6B; goto ultra_20; \
                case 21: _s2 = (_s2 ^ _s10) + (_mega * 0x8BADF00D); goto ultra_21; \
                case 22: _s3 ^= (_a * _s2) >> 13; goto ultra_22; \
                case 23: _s4 = (_s4 << 7) ^ (_s4 >> 25) ^ _s3; goto ultra_23; \
                case 24: _s5 += (_s9 ^ _s3) * 0xC0FFEE42; goto ultra_24; \
                case 25: _s6 = ~_s6 ^ (_mega * 0xDEFEC8ED); goto ultra_25; \
                case 26: _s7 ^= (_s4 ^ _s5 ^ _s6); goto ultra_26; \
                case 27: _s8 = (_s8 * 0x19660D + 0x3C6EF35F) ^ _a; goto ultra_27; \
                case 28: _s9 ^= (_s7 << 15) ^ (_s7 >> 17); goto ultra_28; \
                case 29: _s10 = (_s10 + _s8) * 0x6C078965; goto ultra_29; \
                case 30: _s1 = (_s1 ^ _s9) + (_mega * 0xABCDEF01); goto ultra_30; \
                case 31: _s2 ^= (_a * _s10) >> 9; goto ultra_31; \
                case 32: _s3 = (_s3 << 11) ^ (_s3 >> 21) ^ _s2; goto ultra_32; \
                case 33: _s4 += (_s8 ^ _s2) * 0x12345678; goto ultra_33; \
                case 34: _s5 = ~_s5 ^ (_mega * 0x87654321); goto ultra_34; \
                case 35: _s6 ^= (_s3 ^ _s4 ^ _s5); goto ultra_35; \
                case 36: _s7 = (_s7 * 0x5DEECE66D + 0xB) ^ _a; goto ultra_36; \
                case 37: _s8 ^= (_s6 << 17) ^ (_s6 >> 15); goto ultra_37; \
                case 38: _s9 = (_s9 + _s7) * 0x48271992; goto ultra_38; \
                case 39: _s10 = (_s10 ^ _s8) + (_mega * 0xFEDCBA98); goto ultra_39; \
                case 40: _s1 ^= (_a * _s9) >> 5; goto ultra_40; \
                case 41: _s2 = (_s2 << 13) ^ (_s2 >> 19) ^ _s10; goto ultra_41; \
                case 42: _s3 += (_s7 ^ _s10) * 0x9ABCDEF0; goto ultra_42; \
                case 43: _s4 = ~_s4 ^ (_mega * 0x0FEDCBA9); goto ultra_43; \
                case 44: _s5 ^= (_s2 ^ _s3 ^ _s4); goto ultra_44; \
                case 45: _s6 = (_s6 * 0x25214903917 + 0x11) ^ _a; goto ultra_45; \
                case 46: _s7 ^= (_s5 << 19) ^ (_s5 >> 13); goto ultra_46; \
                case 47: _s8 = (_s8 + _s6) * 0x2545F4914F6CDD1D; goto ultra_47; \
                case 48: _s9 = (_s9 ^ _s7) + (_mega * 0x13579BDF); goto ultra_48; \
                case 49: _s10 ^= (_a * _s8) >> 3; goto ultra_49; \
                case 50: _s1 = (_s1 << 15) ^ (_s1 >> 17) ^ _s9; goto ultra_50; \
                case 51: _s2 += (_s6 ^ _s9) * 0x2468ACE0; goto ultra_51; \
                case 52: _s3 = ~_s3 ^ (_mega * 0x1357924B); goto ultra_52; \
                case 53: _s4 ^= (_s1 ^ _s2 ^ _s3); goto ultra_53; \
                case 54: _s5 = (_s5 * 0x5851F42D4C957F2D + 0x14057B7EF767814F) ^ _a; goto ultra_54; \
                case 55: _s6 ^= (_s4 << 21) ^ (_s4 >> 11); goto ultra_55; \
                case 56: _s7 = (_s7 + _s5) * 0x5555555555555555; goto ultra_56; \
                case 57: _s8 = (_s8 ^ _s6) + (_mega * 0xAAAAAAAA); goto ultra_57; \
                case 58: _s9 ^= (_a * _s7) >> 1; goto ultra_58; \
                case 59: _s10 = (_s10 << 17) ^ (_s10 >> 15) ^ _s8; goto ultra_59; \
                case 60: _s1 += (_s5 ^ _s8) * 0xCCCCCCCC; goto ultra_60; \
                case 61: _s2 = ~_s2 ^ (_mega * 0x33333333); goto ultra_61; \
                case 62: _s3 ^= (_s9 ^ _s10 ^ _s1); goto ultra_62; \
                case 63: _s4 = (_s4 * 0x9999999999999999 + 0x6666666666666666) ^ _a; goto ultra_63; \
            } \
            ultra_0: if (_a % 2) { _s1 += _s2; } else { _s1 ^= _s3; } goto ultra_cont; \
            ultra_1: if (_a % 3) { _s2 *= 0x9E37; } else { _s2 += _s4; } goto ultra_cont; \
            ultra_2: if (_a % 5) { _s3 ^= _s5; } else { _s3 -= _s6; } goto ultra_cont; \
            ultra_3: if (_a % 7) { _s4 += _s7; } else { _s4 ^= _s8; } goto ultra_cont; \
            ultra_4: if (_a % 11) { _s5 *= 0x1337; } else { _s5 += _s9; } goto ultra_cont; \
            ultra_5: if (_a % 13) { _s6 ^= _s10; } else { _s6 -= _s1; } goto ultra_cont; \
            ultra_6: if (_a % 17) { _s7 += _s2; } else { _s7 ^= _s3; } goto ultra_cont; \
            ultra_7: if (_a % 19) { _s8 *= 0xBEEF; } else { _s8 += _s4; } goto ultra_cont; \
            ultra_8: if (_a % 23) { _s9 ^= _s5; } else { _s9 -= _s6; } goto ultra_cont; \
            ultra_9: if (_a % 29) { _s10 += _s7; } else { _s10 ^= _s8; } goto ultra_cont; \
            ultra_10: if (_a % 31) { _s1 *= 0xCAFE; } else { _s1 += _s9; } goto ultra_cont; \
            ultra_11: if (_a % 37) { _s2 ^= _s10; } else { _s2 -= _s1; } goto ultra_cont; \
            ultra_12: if (_a % 41) { _s3 += _s2; } else { _s3 ^= _s3; } goto ultra_cont; \
            ultra_13: if (_a % 43) { _s4 *= 0xF00D; } else { _s4 += _s4; } goto ultra_cont; \
            ultra_14: if (_a % 47) { _s5 ^= _s5; } else { _s5 -= _s6; } goto ultra_cont; \
            ultra_15: if (_a % 53) { _s6 += _s7; } else { _s6 ^= _s8; } goto ultra_cont; \
            ultra_16: if (_a % 59) { _s7 *= 0xDEAD; } else { _s7 += _s9; } goto ultra_cont; \
            ultra_17: if (_a % 61) { _s8 ^= _s10; } else { _s8 -= _s1; } goto ultra_cont; \
            ultra_18: if (_mega % 2) { _s9 += _s2; } else { _s9 ^= _s3; } goto ultra_cont; \
            ultra_19: if (_mega % 3) { _s10 *= 0xBAAD; } else { _s10 += _s4; } goto ultra_cont; \
            ultra_20: if (_mega % 5) { _s1 ^= _s5; } else { _s1 -= _s6; } goto ultra_cont; \
            ultra_21: if (_mega % 7) { _s2 += _s7; } else { _s2 ^= _s8; } goto ultra_cont; \
            ultra_22: if (_mega % 11) { _s3 *= 0xFEED; } else { _s3 += _s9; } goto ultra_cont; \
            ultra_23: if (_mega % 13) { _s4 ^= _s10; } else { _s4 -= _s1; } goto ultra_cont; \
            ultra_24: if (_mega % 17) { _s5 += _s2; } else { _s5 ^= _s3; } goto ultra_cont; \
            ultra_25: if (_mega % 19) { _s6 *= 0xFACE; } else { _s6 += _s4; } goto ultra_cont; \
            ultra_26: if (_mega % 23) { _s7 ^= _s5; } else { _s7 -= _s6; } goto ultra_cont; \
            ultra_27: if (_mega % 29) { _s8 += _s7; } else { _s8 ^= _s8; } goto ultra_cont; \
            ultra_28: if (_mega % 31) { _s9 *= 0xC0DE; } else { _s9 += _s9; } goto ultra_cont; \
            ultra_29: if (_mega % 37) { _s10 ^= _s10; } else { _s10 -= _s1; } goto ultra_cont; \
            ultra_30: if (_mega % 41) { _s1 += _s2; } else { _s1 ^= _s3; } goto ultra_cont; \
            ultra_31: if (_mega % 43) { _s2 *= 0xED; } else { _s2 += _s4; } goto ultra_cont; \
            ultra_32: if (_mega % 47) { _s3 ^= _s5; } else { _s3 -= _s6; } goto ultra_cont; \
            ultra_33: if (_mega % 53) { _s4 += _s7; } else { _s4 ^= _s8; } goto ultra_cont; \
            ultra_34: if (_mega % 59) { _s5 *= 0x1234; } else { _s5 += _s9; } goto ultra_cont; \
            ultra_35: if (_mega % 61) { _s6 ^= _s10; } else { _s6 -= _s1; } goto ultra_cont; \
            ultra_36: if (_mega % 67) { _s7 += _s2; } else { _s7 ^= _s3; } goto ultra_cont; \
            ultra_37: if (_mega % 71) { _s8 *= 0x5678; } else { _s8 += _s4; } goto ultra_cont; \
            ultra_38: if (_mega % 73) { _s9 ^= _s5; } else { _s9 -= _s6; } goto ultra_cont; \
            ultra_39: if (_mega % 79) { _s10 += _s7; } else { _s10 ^= _s8; } goto ultra_cont; \
            ultra_40: if (_mega % 83) { _s1 *= 0x9ABC; } else { _s1 += _s9; } goto ultra_cont; \
            ultra_41: if (_mega % 89) { _s2 ^= _s10; } else { _s2 -= _s1; } goto ultra_cont; \
            ultra_42: if (_mega % 97) { _s3 += _s2; } else { _s3 ^= _s3; } goto ultra_cont; \
            ultra_43: if (_mega % 101) { _s4 *= 0xDEF0; } else { _s4 += _s4; } goto ultra_cont; \
            ultra_44: if (_mega % 103) { _s5 ^= _s5; } else { _s5 -= _s6; } goto ultra_cont; \
            ultra_45: if (_mega % 107) { _s6 += _s7; } else { _s6 ^= _s8; } goto ultra_cont; \
            ultra_46: if (_mega % 109) { _s7 *= 0x1357; } else { _s7 += _s9; } goto ultra_cont; \
            ultra_47: if (_mega % 113) { _s8 ^= _s10; } else { _s8 -= _s1; } goto ultra_cont; \
            ultra_48: if (_mega % 127) { _s9 += _s2; } else { _s9 ^= _s3; } goto ultra_cont; \
            ultra_49: if (_mega % 131) { _s10 *= 0x2468; } else { _s10 += _s4; } goto ultra_cont; \
            ultra_50: if (_mega % 137) { _s1 ^= _s5; } else { _s1 -= _s6; } goto ultra_cont; \
            ultra_51: if (_mega % 139) { _s2 += _s7; } else { _s2 ^= _s8; } goto ultra_cont; \
            ultra_52: if (_mega % 149) { _s3 *= 0xACE0; } else { _s3 += _s9; } goto ultra_cont; \
            ultra_53: if (_mega % 151) { _s4 ^= _s10; } else { _s4 -= _s1; } goto ultra_cont; \
            ultra_54: if (_mega % 157) { _s5 += _s2; } else { _s5 ^= _s3; } goto ultra_cont; \
            ultra_55: if (_mega % 163) { _s6 *= 0x9BDF; } else { _s6 += _s4; } goto ultra_cont; \
            ultra_56: if (_mega % 167) { _s7 ^= _s5; } else { _s7 -= _s6; } goto ultra_cont; \
            ultra_57: if (_mega % 173) { _s8 += _s7; } else { _s8 ^= _s8; } goto ultra_cont; \
            ultra_58: if (_mega % 179) { _s9 *= 0x13579; } else { _s9 += _s9; } goto ultra_cont; \
            ultra_59: if (_mega % 181) { _s10 ^= _s10; } else { _s10 -= _s1; } goto ultra_cont; \
            ultra_60: if (_mega % 191) { _s1 += _s2; } else { _s1 ^= _s3; } goto ultra_cont; \
            ultra_61: if (_mega % 193) { _s2 *= 0x24680; } else { _s2 += _s4; } goto ultra_cont; \
            ultra_62: if (_mega % 197) { _s3 ^= _s5; } else { _s3 -= _s6; } goto ultra_cont; \
            ultra_63: if (_mega % 199) { _s4 += _s7; } else { _s4 ^= _s8; } goto ultra_cont; \
            ultra_cont: chaos_seed ^= (_s1 ^ _s2 ^ _s3 ^ _s4 ^ _s5 ^ _s6 ^ _s7 ^ _s8 ^ _s9 ^ _s10); \
        } \
    } \
    x; \
} while (0)
                    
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

uint8_t* read_file(const char* path, size_t* size)
{
    FILE* f = fopen(path, skCrypt("rb"));
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    *size = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t* buf = (uint8_t*)malloc(*size);
    fread(buf, 1, *size, f);
    fclose(f);
    return buf;
}

static const char* get_filename_only(const char* path)
{
    const char* p = path;
    const char* last = path;
    while (*p)
    {
        if (*p == '/' || *p == '\\') last = p + 1;
        p++;
    }
    return last;
}

static int get_console_width(void);
int64_t find_pattern(uint8_t* data, size_t size, const char* pattern, size_t pat_len);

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
        printf("\x1b[38;2;%d;%d;%dm%c", r, g, b, s[i]);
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

static char* extract_version(uint8_t* data, size_t size)
{
    int64_t pos = find_pattern(data, size, skCrypt("version-"), 8);
    if (pos == -1) return NULL;
    size_t start = (size_t)pos + 8;
    size_t end = start;
    while (end < size && end < start + 32)
    {
        char c = (char)data[end];
        if (c == '\0' || c == '\n' || c == '\r' || c < 32 || c > 126) break;
        end++;
    }
    if (end == start) return NULL;
    size_t len = end - start;
    char* ver = (char*)malloc(len + 1);
    memcpy(ver, data + start, len);
    ver[len] = '\0';
    return ver;
}

size_t replace_and_log(uint8_t* data, size_t size, const char* name, const char* old_s, const char* new_s)
{
    size_t count = 0;
    size_t old_len = strlen(old_s);
    size_t new_len = strlen(new_s);
    size_t pos = 0;
    const char* col_change = skCrypt("\x1b[1;38;2;120;255;120m");
    const char* col_remove = skCrypt("\x1b[1;38;2;255;120;120m");
    while (pos + old_len <= size)
    {
        int64_t at = -1;
        for (size_t i = pos; i + old_len <= size; i++)
        {
            if (memcmp(data + i, old_s, old_len) == 0)
            {
                at = (int64_t)i;
                break;
            }
        }
        if (at < 0) break;
        size_t w = new_len < old_len ? new_len : old_len;
        memcpy(data + at, new_s, w);
        if (old_len > w) memset(data + at + w, 0x00, old_len - w);
        if (new_len > 0)
        {
            printf(skCrypt("%s[%s] %s -> %s\x1b[0m\n"), col_change, name, old_s, new_s);
        }
        else
        {
            printf(skCrypt("%s[%s] removed: %s\x1b[0m\n"), col_remove, name, old_s);
        }
        count++;
        pos = (size_t)at + old_len;
    }
    return count;
}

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
        const char* s = lines[li];
        int len = (int)strlen(s);
        int pad = 0;
        if (width > len) pad = (width - len) / 2;
        for (int sp = 0; sp < pad; sp++) putchar(' ');
        for (int ci = 0; ci < len; ci++)
        {
            double t = (double)(li + ci) / (double)(n + len);
            int r = start_r + (int)((end_r - start_r) * t);
            int g = start_g + (int)((end_g - start_g) * t);
            int b = start_b + (int)((end_b - start_b) * t);
            printf(skCrypt("\x1b[38;2;%d;%d;%dm%c"), r, g, b, s[ci]);
        }
        printf(skCrypt("\x1b[0m\n"));
    }
    const char* w1 = skCrypt("website: https://morose.nizzix.xyz");
    const char* w2 = skCrypt("discord: 0x61d");
    const char* w3 = skCrypt("[ free for life ]");
    int wlen1 = (int)strlen(w1);
    int wlen2 = (int)strlen(w2);
    int wlen3 = (int)strlen(w3);
    int pad1 = 0, pad2 = 0, pad3 = 0;
    if (width > wlen1) pad1 = (width - wlen1) / 2;
    if (width > wlen2) pad2 = (width - wlen2) / 2;
    if (width > wlen3) pad3 = (width - wlen3) / 2;
    for (int sp = 0; sp < pad1; sp++) putchar(' ');
    printf(skCrypt("\x1b[1;38;2;220;140;255m%s\x1b[0m\n"), w1);
    for (int sp = 0; sp < pad2; sp++) putchar(' ');
    printf(skCrypt("\x1b[1;38;2;120;200;255m%s\x1b[0m\n"), w2);
    for (int sp = 0; sp < pad3; sp++) putchar(' ');
    printf(skCrypt("\x1b[1;38;2;120;200;255m%s\x1b[0m\n"), w3);
    printf(skCrypt("\n"));
}

int write_file(const char* path, uint8_t* data, size_t size)
{
    FILE* f = fopen(path, skCrypt("wb"));
    if (!f) return 0;
    fwrite(data, 1, size, f);
    fclose(f);
    return 1;
}

int64_t find_pattern(uint8_t* data, size_t size, const char* pattern, size_t pat_len)
{
    for (size_t i = 0; i < size - pat_len; i++)
    {
        if (memcmp(data + i, pattern, pat_len) == 0)
            return (int64_t)i;
    }
    return -1;
}

size_t replace_all(uint8_t* data, size_t size, const char* old_s, const char* new_s)
{
    size_t count = 0;
    size_t old_len = strlen(old_s);
    size_t new_len = strlen(new_s);
    size_t pos = 0;
    while (pos + old_len <= size)
    {
        int64_t at = -1;
        for (size_t i = pos; i + old_len <= size; i++)
        {
            if (memcmp(data + i, old_s, old_len) == 0)
            {
                at = (int64_t)i;
                break;
            }
        }
        if (at < 0) break;
        size_t w = new_len < old_len ? new_len : old_len;
        memcpy(data + at, new_s, w);
        if (old_len > w)
        {
            memset(data + at + w, 0x00, old_len - w);
        }
        count++;
        pos = (size_t)at + old_len;
    }
    return count;
}

size_t rva_to_offset(uint8_t* data, size_t size, uint32_t rva)
{
    if (size < 0x400) return 0;
    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)data;
    if (dos->e_magic != 0x5A4D) return 0;
    IMAGE_NT_HEADERS64* nt = (IMAGE_NT_HEADERS64*)(data + dos->e_lfanew);
    if (nt->Signature != 0x4550) return 0;
    IMAGE_SECTION_HEADER* secs = (IMAGE_SECTION_HEADER*)((uint8_t*)&nt->OptionalHeader + nt->FileHeader.SizeOfOptionalHeader);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++)
    {
        uint32_t va = secs[i].VirtualAddress;
        uint32_t vsz = secs[i].Misc.VirtualSize;
        if (rva >= va && rva < va + vsz)
            return secs[i].PointerToRawData + (rva - va);
    }
    return 0;
}

uint32_t offset_to_rva(uint8_t* data, size_t size, size_t off)
{
    if (off >= size) return 0;
    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)data;
    if (dos->e_magic != 0x5A4D) return 0;
    IMAGE_NT_HEADERS64* nt = (IMAGE_NT_HEADERS64*)(data + dos->e_lfanew);
    if (nt->Signature != 0x4550) return 0;
    IMAGE_SECTION_HEADER* secs = (IMAGE_SECTION_HEADER*)((uint8_t*)&nt->OptionalHeader + nt->FileHeader.SizeOfOptionalHeader);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++)
    {
        uint32_t raw = secs[i].PointerToRawData;
        uint32_t raw_end = raw + secs[i].SizeOfRawData;
        if (off >= raw && off < raw_end)
            return secs[i].VirtualAddress + (uint32_t)(off - raw);
    }
    return 0;
}

size_t find_lea_to_rva(uint8_t* data, size_t size, uint32_t target_rva)
{
    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)data;
    if (dos->e_magic != 0x5A4D) return 0;
    IMAGE_NT_HEADERS64* nt = (IMAGE_NT_HEADERS64*)(data + dos->e_lfanew);
    if (nt->Signature != 0x4550) return 0;
    IMAGE_SECTION_HEADER* secs = (IMAGE_SECTION_HEADER*)((uint8_t*)&nt->OptionalHeader + nt->FileHeader.SizeOfOptionalHeader);
    for (int s = 0; s < nt->FileHeader.NumberOfSections; s++)
    {
        if ((secs[s].Characteristics & 0x20) == 0) continue;
        size_t start = secs[s].PointerToRawData;
        size_t end = start + secs[s].SizeOfRawData;
        if (end > size) end = size;
        for (size_t i = start; i + 7 <= end; i++)
        {
            if (data[i] == 0x48 && data[i + 1] == 0x8D)
            {
                uint8_t modrm = data[i + 2];
                if ((modrm & 0xC0) == 0x00 && (modrm & 0x07) == 0x05)
                {
                    int32_t disp = *(int32_t*)(data + i + 3);
                    uint32_t instr_end_rva = offset_to_rva(data, size, i) + 7;
                    uint32_t tgt = instr_end_rva + disp;
                    if (tgt == target_rva)
                        return i;
                }
            }
        }
    }
    return 0;
}

void title(const char* s)
{
    SetConsoleTitleA(s);
}

int main(int argc, char** argv)
{


    system(skCrypt("cls"));
    title(skCrypt("Valex External Patcher - by https://morose.nizzix.xyz - Free for life"));
    set_ansi_console();
    set_thin_cursor();
    enable_blur_behind(GetConsoleWindow());
    if (argc < 2)
    {
        set_ansi_console();
        print_gradient_banner();
        printf(skCrypt("usage: %s <target.exe>\n"), argv[0]);
        return 1;
    }

    size_t size = 0;
    uint8_t* data = read_file(argv[1], &size);
    if (!data)
    {
        printf(skCrypt("failed to open\n"));
        return 1;
    }

    set_ansi_console();
    print_gradient_banner();
    {
        char info[256];
        const char* fname = get_filename_only(argv[1]);
        double kb = (double)size / 1024.0;
        snprintf(info, sizeof(info), skCrypt("[%s] -> %.2f KB"), fname, kb);
        gradient_center_line(info);
        
        char* ver = extract_version(data, size);
        if (ver)
        {
            char vline[256];
            snprintf(vline, sizeof(vline), skCrypt("supported: version-%s [ can be wrong because they are dumbass and don't edit it ]"), ver);
            gradient_center_line(vline);
            free(ver);
        }
        printf(skCrypt("\n"));
    }

    size_t r1 = replace_and_log(data, size, skCrypt("extkey"), skCrypt("https://extkey.Valex.io/"), skCrypt("https://morose.nizzix.xyz"));
    size_t r2 = replace_and_log(data, size, skCrypt("discord"), skCrypt("https://discord.gg/Valex"), skCrypt("https://nizzix.xyz"));
    size_t r3 = replace_and_log(data, size, skCrypt("product"), skCrypt("https://1cheats.com/store/product/41-Valex-external-key-bypass-lifetime-license/"), skCrypt(""));
    size_t r4 = replace_and_log(data, size, skCrypt("brand"), skCrypt("VALEX V5"), skCrypt("nizzix"));
    size_t r5 = replace_and_log(data, size, skCrypt("brand"), skCrypt("Valex [V5] ROBLOX (LIVE) {PUBLISH}"), skCrypt("https://morose.nizzix.xyz"));
    printf(skCrypt("\n"));

    int64_t str_off = find_pattern(data, size, skCrypt("Authentication successful."), 26);
    if (str_off == -1)
    {
        printf(skCrypt("string not found\n"));
        free(data);
        return 1;
    }
    uint32_t str_rva = offset_to_rva(data, size, (size_t)str_off);
    if (!str_rva)
    {
        printf(skCrypt("rva fail\n"));
        free(data);
        return 1;
    }
    size_t lea_off = find_lea_to_rva(data, size, str_rva);
    if (!lea_off)
    {
        printf(skCrypt("lea not found\n"));
        free(data);
        return 1;
    }
    int64_t loader_str_off = find_pattern(data, size, skCrypt("Valex Loader"), 12);
    if (loader_str_off == -1)
    {
        printf(skCrypt("loader string not found\n"));
        free(data);
        return 1;
    }
    uint32_t loader_str_rva = offset_to_rva(data, size, (size_t)loader_str_off);
    size_t loader_lea_off = find_lea_to_rva(data, size, loader_str_rva);
    if (!loader_lea_off)
    {
        printf(skCrypt("loader lea not found\n"));
        free(data);
        return 1;
    }
    size_t call_off = 0;
    size_t jnz_off = 0;
    for (size_t scan = loader_lea_off; scan < loader_lea_off + 32; scan++)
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
                            call_off = scan3;
                            for (size_t scan4 = scan3 + 5; scan4 < scan3 + 16; scan4++)
                            {
                                if (data[scan4] == 0x75 || (data[scan4] == 0x0F && data[scan4 + 1] == 0x85))
                                {
                                    jnz_off = scan4;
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
    if (!call_off || !jnz_off)
    {
        printf(skCrypt("call not found\n"));
        free(data);
        return 1;
    }
    uint32_t call_rva = offset_to_rva(data, size, call_off);
    uint32_t target_rva = offset_to_rva(data, size, lea_off);
    int32_t new_disp = (int32_t)((int64_t)target_rva - (int64_t)(call_rva + 5));
    data[call_off] = 0xE9;
    *(int32_t*)(data + call_off + 1) = new_disp;
    {
        char pline[256];
        char addr1[16], addr2[16];
        snprintf(addr1, sizeof(addr1), "sub_%X", call_rva);
        snprintf(addr2, sizeof(addr2), "loc_%X", target_rva);
        snprintf(pline, sizeof(pline), skCrypt("call %s replaced -> jmp %s"), addr1, addr2);
        
        const int start_r = 200, start_g = 80, start_b = 235;
        const int end_r = 70, end_g = 170, end_b = 255;
        int len = (int)strlen(pline);
        
        for (int i = 0; i < len; i++)
        {
            if (strncmp(&pline[i], addr1, strlen(addr1)) == 0)
            {
                printf("\x1b[38;2;255;215;0m%s\x1b[0m", addr1);
                i += strlen(addr1) - 1;
            }
            else if (strncmp(&pline[i], addr2, strlen(addr2)) == 0)
            {
                printf("\x1b[38;2;255;215;0m%s\x1b[0m", addr2);
                i += strlen(addr2) - 1;
            }
            else
            {
                double t = (double)i / (double)(len);
                int r = start_r + (int)((end_r - start_r) * t);
                int g = start_g + (int)((end_g - start_g) * t);
                int b = start_b + (int)((end_b - start_b) * t);
                printf("\x1b[38;2;%d;%d;%dm%c", r, g, b, pline[i]);
            }
        }
        printf(skCrypt("\x1b[0m\n"));
    }

    char out_path[MAX_PATH];
    const char* fname = get_filename_only(argv[1]);
    char base[MAX_PATH];
    size_t flen = strlen(fname);
    if (flen > 4 && strcmp(fname + flen - 4, skCrypt(".exe")) == 0)
    {
        strncpy(base, fname, flen - 4);
        base[flen - 4] = '\0';
    }
    else
    {
        strcpy(base, fname);
    }
    snprintf(out_path, MAX_PATH, skCrypt("%s.nizix.exe"), base);

    if (write_file(out_path, data, size))
    {
        {
            char sline[MAX_PATH + 32];
            snprintf(sline, sizeof(sline), skCrypt("saved to: %s"), out_path);
            gradient_line(sline);
            printf(skCrypt("\n"));
        }
    }
    else
    {
        printf(skCrypt("failed to write output\n"));
    }

    free(data);
    gradient_center_line(skCrypt("press enter to exit"));
    getchar();
    return 0;
}