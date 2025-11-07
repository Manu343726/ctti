#ifndef CTTI_DETAIL_HASH_HPP
#define CTTI_DETAIL_HASH_HPP

#include <cstdint>

namespace ctti
{
    namespace detail
    {
        // From https://github.com/foonathan/string_id. As usually, thanks Jonathan.

        using hash_t = std::uint64_t;

        // See http://www.isthe.com/chongo/tech/comp/fnv/#FNV-param
        constexpr hash_t fnv_basis = 14695981039346656037ull;
        constexpr hash_t fnv_prime = 1099511628211ull;

        // FNV-1a 64 bit hash
        constexpr hash_t fnv1a_hash(std::size_t n, const char *str, hash_t hash = fnv_basis)
        {
            // 处理空指针和空字符串
            if(str == nullptr || n == 0)
            {
                return fnv_basis; // 返回预设哈希值
            }
            return n > 0 ? fnv1a_hash(n - 1, str + 1, (hash ^ *str) * fnv_prime) : hash;
        }

        template<std::size_t N>
        constexpr hash_t fnv1a_hash(const char (&array)[N])
        {
            return fnv1a_hash(N - 1, &array[0]);
        }

        // 处理空指针的特化版本
        constexpr hash_t fnv1a_hash(const char *str)
        {
            if(str == nullptr)
            {
                return fnv_basis;
            }
            return fnv1a_hash(length(str), str);
        }

        // 辅助函数：计算字符串长度
        constexpr std::size_t length(const char *str)
        {
            return str == nullptr ? 0 : (*str ? 1 + length(str + 1) : 0);
        }
    }
}

#endif /* CTTI_DETAIL_HASH_HPP */
