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
#include "utils/fnv.h"

#include <string>
#include <string_view>
#include <variant>

#include <fmt/format.h>
#include <fmt/printf.h>

namespace Profiler
{
    /***********************************************************************************\

    Class:
        String

    Description:
        A unified string class that either wraps a compile-time string without
        copying it into internal buffer, or acquires ownership of the data when needed.

    \***********************************************************************************/
    class String
    {
        using DataVariant = std::variant<std::nullptr_t, std::string, std::string_view, const char*, const fmt::memory_buffer*>;
        enum
        {
            eNull,
            eString,
            eStringView,
            eConstChar,
            eMemoryBuffer
        };

        template<int Index, typename Type>
        static constexpr bool DataVariantIndexMatchesType =
            std::is_same_v<
                decltype( std::get<Index>( std::declval<DataVariant>() ) ),
                decltype( std::get<Type>( std::declval<DataVariant>() ) )>;

        static_assert( DataVariantIndexMatchesType<eNull, std::nullptr_t> );
        static_assert( DataVariantIndexMatchesType<eString, std::string> );
        static_assert( DataVariantIndexMatchesType<eStringView, std::string_view> );
        static_assert( DataVariantIndexMatchesType<eConstChar, const char*> );
        static_assert( DataVariantIndexMatchesType<eMemoryBuffer, const fmt::memory_buffer*> );

    public:
        typedef std::string_view::iterator iterator;
        typedef std::string_view::const_iterator const_iterator;

        inline static constexpr auto npos = std::string_view::npos;

        constexpr String( std::nullptr_t = nullptr )
            : m_Data( nullptr )
        {
        }

        constexpr String( const char* str )
            : m_Data( str )
        {
        }

        constexpr String( const std::string_view& strv )
            : m_Data( strv )
        {
        }

        String( const std::string& str )
            : m_Data( str )
        {
        }

        String( std::string&& str )
            : m_Data( std::move( str ) )
        {
        }

        String( const fmt::memory_buffer* str )
            : m_Data( str )
        {
        }

        constexpr std::string_view view() const&
        {
            switch( m_Data.index() )
            {
            case eString:
                return std::get<eString>( m_Data );

            case eStringView:
                return std::get<eStringView>( m_Data );

            case eConstChar:
                if( const char* pStr = std::get<eConstChar>( m_Data ) )
                    return std::string_view( pStr );
                return std::string_view();

            case eMemoryBuffer:
                if( const fmt::memory_buffer* pBuffer = std::get<eMemoryBuffer>( m_Data ) )
                    return std::string_view( pBuffer->data(), pBuffer->size() );
                return std::string_view();

            default:
                return std::string_view();
            }
        }

        std::string str() const&
        {
            return std::string( view() );
        }

        std::string str() &&
        {
            switch( m_Data.index() )
            {
            case eString:
                return std::move( std::get<eString>( m_Data ) );

            default:
                return std::string( view() );
            }
        }

        const char* c_str()
        {
            switch( m_Data.index() )
            {
            case eString:
                return std::get<eString>( m_Data ).c_str();

            case eStringView:
                // String view does not guarantee null-termination.
                m_Data = std::string( std::get<eStringView>( m_Data ) );
                return std::get<std::string>( m_Data ).c_str();

            case eConstChar:
                return std::get<eConstChar>( m_Data );

            case eMemoryBuffer:
                if( const fmt::memory_buffer* pBuffer = std::get<eMemoryBuffer>( m_Data ) )
                    return pBuffer->data();
                return nullptr;

            default:
                return nullptr;
            }
        }

        // STL-like interface for compatibility with std::string_view and std::string
        constexpr size_t length() const { return view().length(); }
        constexpr size_t size() const { return view().length(); }
        constexpr bool empty() const { return length() == 0; }

        constexpr auto begin() const { return view().begin(); }
        constexpr auto end() const { return view().end(); }
        constexpr auto cbegin() const { return view().cbegin(); }
        constexpr auto cend() const { return view().cend(); }

        constexpr const char* data() const { return view().data(); }
        constexpr char at( size_t pos ) const { return view().at( pos ); }
        constexpr char front() const { return view().front(); }
        constexpr char back() const { return view().back(); }

        constexpr size_t find( const std::string_view& str, size_t pos = 0 ) const { return view().find( str, pos ); }
        constexpr size_t rfind( const std::string_view& str, size_t pos = npos ) const { return view().rfind( str, pos ); }

        constexpr bool starts_with( const std::string_view& str ) const
        {
            const std::string_view d = view();
            return ( d.length() >= str.length() ) &&
                   ( d.substr( 0, str.length() ) == str );
        }

        constexpr bool ends_with( const std::string_view& str ) const
        {
            const std::string_view d = view();
            return ( d.length() >= str.length() ) &&
                   ( d.substr( d.length() - str.length(), str.length() ) == str );
        }

        constexpr bool contains( const std::string_view& str, size_t pos = 0 ) const
        {
            return find( str, pos ) != npos;
        }

        String substr( size_t pos, size_t count = npos ) const
        {
            switch( m_Data.index() )
            {
            case eString:
                return String( std::get<eString>( m_Data ).substr( pos, count ) );

            default:
                return String( view().substr( pos, count ) );
            }
        }

        String subview( size_t pos, size_t count = npos ) const
        {
            return String( view().substr( pos, count ) );
        }

        // Modifications
        void clear() { m_Data = std::string_view(); }

        void assign( const std::string_view& strv ) { m_Data = strv; }
        void assign( const std::string& str ) { m_Data = str; }
        void assign( std::string&& str ) { m_Data = std::move( str ); }
        void assign( const String& other ) { m_Data = other.m_Data; }
        void assign( String&& other ) { m_Data = std::move( other.m_Data ); }

        void append( const char* pStr ) { m_Data = rvalue().str().append( pStr ); }
        void append( const std::string_view& strv ) { m_Data = rvalue().str().append( strv ); }
        void append( const std::string& str ) { m_Data = rvalue().str().append( str ); }
        void append( const String& other ) { append( other.view() ); }

        // Operators
        explicit operator std::string() const& { return std::string( view() ); }
        operator std::string() && { return std::move( rvalue().str() ); }

        constexpr operator std::string_view() const { return view(); }

        constexpr char operator[]( size_t pos ) const { return view()[pos]; }

        constexpr bool operator==( const String& other ) const { return view() == other.view(); }
        constexpr bool operator!=( const String& other ) const { return view() != other.view(); }

    private:
        DataVariant m_Data;

        String&& rvalue() & { return static_cast<String&&>( *this ); }
    };

    namespace Str
    {
        namespace Impl_
        {
            inline fmt::memory_buffer& NextFormatBuffer()
            {
                constexpr size_t bufferCount = 4;
                thread_local fmt::memory_buffer buffers[bufferCount];
                thread_local size_t bufferIndex = 0;

                fmt::memory_buffer& buffer = buffers[bufferIndex];
                buffer.reserve( 256u );

                bufferIndex = ( bufferIndex + 1 ) % bufferCount;
                return buffer;
            }
        }

        template<typename Buffer, typename... Args>
        inline void FormatTo( Buffer& buffer, const fmt::format_string<Args...>& fmt, Args&&... args )
        {
            // A version of format that allows formatting into a user-provided buffer.
            buffer.clear();
            fmt::format_to( std::back_inserter( buffer ), fmt, std::forward<Args>( args )... );
            buffer.push_back( '\0' );
        }

        template<typename... Args>
        inline String Format( const fmt::format_string<Args...>& fmt, Args&&... args )
        {
            // Acquire a thread-local buffer to format into.
            fmt::memory_buffer& buffer = Impl_::NextFormatBuffer();
            FormatTo( buffer, fmt, std::forward<Args>( args )... );
            return String( &buffer );
        }

        template<typename Arg>
        inline String Format( Arg&& arg )
        {
            return fmt::to_string( std::forward<Arg>( arg ) );
        }
    }
}

template<>
struct fmt::formatter<Profiler::String> : fmt::formatter<std::string_view>
{
    template<typename FormatContext>
    auto format( const Profiler::String& str, FormatContext& ctx )
    {
        return fmt::formatter<std::string_view>::format( str.view(), ctx );
    }
};
