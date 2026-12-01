// Copyright (c) 2026 Lukasz Stalmirski
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#pragma once
#include <string.h>

#include <algorithm>
#include <string>
#include <string_view>

#include <fmt/format.h>
#include <fmt/printf.h>

// Helper macro for converting non-string literals to C string literals
#define PROFILER_MAKE_STRING_IMPL( LIT ) #LIT
#define PROFILER_MAKE_STRING( LIT ) PROFILER_MAKE_STRING_IMPL( LIT )

// Shorthands for string comparison functions
#define PROFILER_STREQ( STR1, STR2 ) ( Profiler::Str::Equals<Profiler::Str::CaseSensitive>( ( STR1 ), ( STR2 ) ) )
#define PROFILER_STREQI( STR1, STR2 ) ( Profiler::Str::Equals<Profiler::Str::CaseInsensitive>( ( STR1 ), ( STR2 ) ) )

namespace Profiler::Str
{
    static constexpr char HexDigits[] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F' };
    static_assert( sizeof( HexDigits ) == 16 );

    /*************************************************************************\

    Enum:
        CaseSensitivity

    \*************************************************************************/
    enum CaseSensitivity
    {
        CaseSensitive,
        CaseInsensitive
    };

    /*********************************************************************\

    Function:
        GetNextFormatBuffer

    Description:
        Acquire next memory buffer for string formatting.
        There are 8 buffers available per thread, allowing for 8 nested
        formatting calls.

    \*********************************************************************/
    inline fmt::memory_buffer& GetNextFormatBuffer()
    {
        constexpr size_t bufferCount = 8;

        thread_local fmt::memory_buffer buffers[bufferCount];
        thread_local size_t bufferIndex = 0;

        fmt::memory_buffer& buffer = buffers[bufferIndex];
        buffer.reserve( 256u );
        buffer.clear();

        bufferIndex = ( bufferIndex + 1 ) % bufferCount;

        return buffer;
    }

    /*************************************************************************\

    Function:
        FormatTo

    Description:
        Format string into provided buffer and return pointer to the buffer data.
        The returned string is always null-terminated.

    \*************************************************************************/
    template<typename Buffer, typename... Args>
    inline auto FormatTo( Buffer& output, const fmt::format_string<Args...>& format, Args&&... args )
        -> decltype( std::data( std::declval<const Buffer>() ) )
    {
        auto outputIt = std::back_inserter( output );
        fmt::format_to( outputIt, format, std::forward<Args>( args )... );

        if constexpr( !std::is_same_v<Buffer, std::string> )
        {
            *outputIt = 0;
        }

        return std::data( output );
    }

    /*************************************************************************\

    Function:
        Format

    Description:
        Format string and return pointer to the buffer data.
        The returned string is always null-terminated.

    \*************************************************************************/
    template<typename... Args>
    inline const char* Format( const fmt::format_string<Args...>& format, Args&&... args )
    {
        return FormatTo( GetNextFormatBuffer(), format, std::forward<Args>( args )... );
    }

    /*************************************************************************\

    Function:
        Sprintf

    Description:
        Format string using printf-style formatting and return pointer to the
        buffer data. The returned string is always null-terminated.

    \*************************************************************************/
    template<typename... Args>
    inline const char* Sprintf( const char* format, Args&&... args )
    {
        auto& buffer = GetNextFormatBuffer();
        fmt::detail::vprintf( buffer, format,
            fmt::make_format_args( std::forward<Args>( args )... ) );

        buffer.push_back( 0 );

        return std::data( buffer );
    }

    /*************************************************************************\

    Function:
        Length

    Description:
        Calculate length of a null-terminated string.

    \*************************************************************************/
    template<typename CharT>
    inline constexpr size_t Length( const CharT* const& pString )
    {
        size_t length = 0;
        if( pString != nullptr )
        {
            while( pString[length] )
            {
                length++;
            }
        }
        return length;
    }

    /*************************************************************************\

    Function:
        Copy

    Description:
        Copy string from source to destination buffer, ensuring null-termination.
        The destination buffer size must be provided to avoid buffer overruns.

    \*************************************************************************/
    template<typename CharT>
    inline void Copy( CharT* pDst, size_t dstSize, const CharT* pSrc, size_t srcSize )
    {
        if( dstSize > 0 )
        {
            // Avoid buffer overruns.
            const size_t maxCopySize = std::min( dstSize, srcSize );

            size_t copySize = 0;
            while( ( *pSrc ) && ( copySize < maxCopySize ) )
            {
                *( pDst++ ) = *( pSrc++ );
                copySize++;
            }

            // Write null terminator at the end of the copied string.
            if( ( maxCopySize == dstSize ) && ( copySize == maxCopySize ) )
            {
                // If the source string did not fit in the destination buffer,
                // the null terminator must be inserted in the place of the last copied character,
                // because currently pDst points at the end of the available memory.
                pDst[-1] = 0;
            }
            else
            {
                // If there is still place in the destination buffer,
                // insert the null terminator after the last copied character.
                *pDst = 0;
            }
        }
    }

    template<typename CharT, size_t dstSize, size_t srcSize>
    inline void Copy( CharT ( &dst )[dstSize], const CharT ( &src )[srcSize] )
    {
        static_assert( dstSize >= srcSize,
            "The destination buffer is insufficient to receive a full copy of the string. "
            "The resulting string would be truncated." );

        Copy( dst, dstSize, src, srcSize );
    }

    template<typename CharT, size_t dstSize>
    inline void Copy( CharT ( &dst )[dstSize], const CharT* pSrc, size_t srcSize )
    {
        Copy( dst, dstSize, pSrc, srcSize );
    }

    template<typename CharT, size_t srcSize>
    inline void Copy( CharT* pDst, size_t dstSize, const CharT ( &src )[srcSize] )
    {
        Copy( pDst, dstSize, src, srcSize );
    }

    /*************************************************************************\

    Function:
        Duplicate

    Description:
        Copy string from source to newly allocated buffer, ensuring null-termination.

    \*************************************************************************/
    template<typename CharT>
    inline CharT* Duplicate( const CharT* pString, size_t maxCount )
    {
        if( maxCount == 0 )
        {
            // Nothing to duplicate.
            return nullptr;
        }

        // Allocate space for the duplicated string.
        CharT* pDuplicated = static_cast<CharT*>( malloc( ( maxCount + 1 ) * sizeof( CharT ) ) );
        if( pDuplicated == nullptr )
        {
            // Failed to duplicate the string.
            return nullptr;
        }

        // Copy the source string to the new string.
        Copy( pDuplicated, maxCount + 1, pString, maxCount );

        return pDuplicated;
    }

    template<typename CharT, size_t srcSize>
    inline CharT* Duplicate( const CharT ( &string )[srcSize] )
    {
        return Duplicate( string, Length( string ) );
    }

    template<typename CharT>
    inline CharT* Duplicate( const CharT* const& pString )
    {
        return Duplicate( pString, Length( pString ) );
    }

    /*************************************************************************\

    Function:
        Append

    Description:
        Append string to the end of the destination buffer, ensuring null-termination.

    \*************************************************************************/
    template<typename CharT>
    inline CharT* Append( CharT* pBuffer, const CharT* pString )
    {
        while( *pString )
        {
            *pBuffer++ = *pString++;
        }
        *pBuffer = 0;
        return pBuffer;
    }

    /*************************************************************************\

    Function:
        Append

    Description:
        Append character to the end of the destination buffer, ensuring null-termination.

    \*************************************************************************/
    template<typename CharT>
    inline CharT* Append( CharT* pBuffer, CharT ch )
    {
        *pBuffer++ = ch;
        *pBuffer = 0;
        return pBuffer;
    }

    /*************************************************************************\

    Function:
        Hex

    Description:
        Return hexadecimal representation of the given value in the provided buffer.

    \*************************************************************************/
    template<typename CharT, typename T>
    inline std::enable_if_t<std::is_integral_v<T>, CharT*> Hex( CharT* pBuffer, T value )
    {
        static constexpr size_t bitcount = sizeof( T ) * 8;
        static constexpr size_t wordcount = bitcount / 4;

        for( size_t i = 0; i < wordcount; ++i )
        {
            // Begin with most significant bit:
            // out[0] = hex[ (V >> 60) & 0xF ]
            // out[1] = hex[ (V >> 56) & 0xF ]
            *pBuffer++ = HexDigits[( value >> ( bitcount - ( ( i + 1 ) << 2 ) ) ) & 0xF];
        }

        *pBuffer = 0;
        return pBuffer;
    }

    /*************************************************************************\

    Function:
        Hex

    Description:
        Return hexadecimal representation of the given data in the provided buffer.

    \*************************************************************************/
    template<typename CharT, typename T>
    inline CharT* Hex( CharT* pBuffer, const T* pData, size_t dataCount = 1 )
    {
        const size_t dataSize = dataCount * sizeof( T );

        for( int i = 0; i < dataSize; ++i )
        {
            const int byte = reinterpret_cast<const char*>( pData )[i] & 0xFF;
            *pBuffer++ = HexDigits[byte >> 4];
            *pBuffer++ = HexDigits[byte & 0xF];
        }

        *pBuffer = 0;
        return pBuffer;
    }

    /*************************************************************************\

    Function:
        CharLower

    Description:
        Convert character to lower case.

    \*************************************************************************/
    template<typename CharT>
    inline constexpr CharT CharLower( CharT ch )
    {
        if( ch >= static_cast<CharT>( 'A' ) && ch <= static_cast<CharT>( 'Z' ) )
        {
            // Constexpr path for ASCII characters.
            return ch + ( static_cast<CharT>( 'a' ) - static_cast<CharT>( 'A' ) );
        }
        else
        {
            return static_cast<CharT>( std::tolower( static_cast<int>( ch ) ) );
        }
    }

    /*************************************************************************\

    Function:
        CharEquals

    Description:
        Check if two characters are equal.

    \*************************************************************************/
    template<CaseSensitivity caseSensitivity, typename CharT>
    inline constexpr bool CharEquals( CharT ch1, CharT ch2 )
    {
        static_assert(
            caseSensitivity == CaseSensitive || caseSensitivity == CaseInsensitive,
            "Invalid CaseSensitivity value" );

        if constexpr( caseSensitivity == CaseSensitive )
        {
            return ch1 == ch2;
        }
        else if constexpr( caseSensitivity == CaseInsensitive )
        {
            return CharLower( ch1 ) == CharLower( ch2 );
        }
        else
        {
            return false;
        }
    }

    /*************************************************************************\

    Function:
        Equals

    Description:
        Check if two strings are equal.

    \*************************************************************************/
    template<CaseSensitivity caseSensitivity, typename CharT>
    inline constexpr bool Equals( const CharT* pStr1, const CharT* pStr2 )
    {
        while( *pStr1 && *pStr2 && CharEquals<caseSensitivity>( *pStr1, *pStr2 ) )
        {
            pStr1++;
            pStr2++;
        }

        return ( *pStr1 == 0 ) && ( *pStr2 == 0 );
    }

    /*************************************************************************\

    Function:
        Equals

    Description:
        Check if two strings are equal.

    \*************************************************************************/
    template<typename CharT>
    inline constexpr bool Equals( const CharT* pStr1, const CharT* pStr2, CaseSensitivity caseSensitivity = CaseSensitive )
    {
        switch( caseSensitivity )
        {
        case CaseSensitive:
        {
            return Equals<CaseSensitive>( pStr1, pStr2 );
        }
        case CaseInsensitive:
        {
            return Equals<CaseInsensitive>( pStr1, pStr2 );
        }
        default:
        {
            return false;
        }
        }
    }

    /*************************************************************************\

    Function:
        Find

    Description:
        Find substring in a string and return index of the first occurrence.
        If the substring is not found, SIZE_MAX is returned.

    \*************************************************************************/
    template<CaseSensitivity caseSensitivity, typename CharT>
    inline constexpr size_t Find( const CharT* pStr, const CharT* pSubstr )
    {
        if( *pSubstr == 0 )
        {
            // Empty substring matches at the start
            return 0;
        }

        const CharT* pStrCur = pStr;
        while( *pStrCur )
        {
            if( CharEquals<caseSensitivity>( *pStrCur, *pSubstr ) )
            {
                // Potential match
                const CharT* pStrMatch = pStrCur;
                const CharT* pSubstrMatch = pSubstr;
                while( *pStrMatch && *pSubstrMatch && CharEquals<caseSensitivity>( *pStrMatch, *pSubstrMatch ) )
                {
                    pStrMatch++;
                    pSubstrMatch++;
                }

                if( *pSubstrMatch == 0 )
                {
                    // Full match
                    return static_cast<size_t>( pStrCur - pStr );
                }
            }

            pStrCur++;
        }

        return SIZE_MAX;
    }

    /*************************************************************************\

    Function:
        Find

    Description:
        Find substring in a string and return index of the first occurrence.
        If the substring is not found, SIZE_MAX is returned.

    \*************************************************************************/
    template<typename CharT>
    inline constexpr size_t Find( const CharT* pStr, const CharT* pSubstr, CaseSensitivity caseSensitivity = CaseSensitive )
    {
        switch( caseSensitivity )
        {
        case CaseSensitive:
        {
            return Find<CaseSensitive>( pStr, pSubstr );
        }
        case CaseInsensitive:
        {
            return Find<CaseInsensitive>( pStr, pSubstr );
        }
        default:
        {
            return SIZE_MAX;
        }
        }
    }
}
