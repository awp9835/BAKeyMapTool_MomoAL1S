#pragma once
#include <vector>
#include <string>
#include <cstring>
#include <utility>
#include <cstdint>

template <typename CharType> class MomoStringTools
{
public:	
	static inline constexpr size_t constexpr_strlen(const CharType* str)
	{
		return (str[0] != 0) ? constexpr_strlen(str + 1) + 1 : 0;
	}	

private:

	static constexpr const char* SpaceCharacters = " \t\n\r\f\v";
	static constexpr const wchar_t* SpaceCharactersW = L" \t\n\r\f\v";

	template<typename _CharType = CharType>
	static inline constexpr typename std::enable_if<std::is_same<_CharType, char>::value,
		size_t >::type space_charset_length()
	{
		return constexpr_strlen(SpaceCharacters);
	}
	template<typename _CharType = CharType>
	static inline constexpr typename std::enable_if<std::is_same<_CharType, wchar_t>::value,
		size_t >::type space_charset_length()
	{
		return constexpr_strlen(SpaceCharactersW);
	}

	static inline constexpr size_t std_string_npos()
	{
		return std::basic_string<CharType>::npos;
	}

	template<typename _CharType = CharType>
	static inline typename std::enable_if<std::is_same<_CharType, char>::value, 
		size_t >::type strlen_with_type(const CharType* str)
	{
		return strlen(str);
	}
	template<typename _CharType = CharType>
	static inline typename std::enable_if<std::is_same<_CharType, wchar_t>::value, 
		size_t >::type strlen_with_type(const CharType* str)
	{
		return wcslen(str);
	}

	static inline bool is_one_of_x(const CharType c, const CharType* charset, const size_t setsize)
	{
		for (size_t j = 0; j < setsize; j++)
		{
			if (c == charset[j]) return true;
		}
		return false;
	}

public:

	typedef std::pair<size_t, size_t> IndexInterval; //normal: [s,s+len) ; empty: [s,s);
	
	static inline bool equals(const IndexInterval& a, const IndexInterval& b)
	{
		if (a.first == a.second) return b.first == b.second;
		else return a.first == b.first && a.second == b.second;
	}

	static inline bool is_empty(const IndexInterval& a)
	{
		return a.first == a.second;  
	}

	static inline bool is_one_of(const CharType c, const CharType* charset)
	{
		return is_one_of_x(c, charset, strlen_with_type(charset));
	}

	template<typename _CharType = CharType>
	static inline typename std::enable_if < std::is_same<_CharType, char>::value,
		bool >::type is_space_char(const CharType c)
	{
		constexpr size_t setsize = space_charset_length();
		return is_one_of_x(c, SpaceCharacters, setsize);
	}
	template<typename _CharType = CharType>
	static inline typename std::enable_if < std::is_same<_CharType, wchar_t>::value,
		bool >::type is_space_char(const CharType c)
	{
		constexpr size_t setsize = space_charset_length();
		return is_one_of_x(c, SpaceCharactersW, setsize);
	}

private:

	static inline IndexInterval trim_x(const CharType* str, const size_t length, const IndexInterval& subii)
	{
		constexpr size_t npos = std_string_npos();
		size_t start = npos;
		size_t right = std::min(subii.second, length);
		for (size_t i = subii.first; i < right; i++)
		{
			if (!is_space_char(str[i]))
			{
				start = i; break;
			}
		}
		if (start != npos)
		{
			for (size_t i = right; i > start; i--)
			{
				if (!is_space_char(str[i - 1])) return IndexInterval(start, i);
			}
			return IndexInterval(start, start + 1);
		}
		else return IndexInterval(0u, 0u);
	}

	static inline std::vector<IndexInterval> split_trim_x(const CharType* str, const size_t length, 
		const CharType* cset, size_t limit = SIZE_MAX)
	{
		constexpr size_t npos = std_string_npos();

		std::vector<IndexInterval> itvlist;
		size_t clen = strlen_with_type(cset);
		size_t start = npos, lastns = npos;
		for (size_t i = 0; i < length; i++)
		{
			if (!is_space_char(str[i])) //is non-space
			{
				if (start == npos) start = i; //is non-space start
				if (limit > 1 && is_one_of_x(str[i], cset, clen)) //is non-space separator
				{
					if (lastns != npos) itvlist.push_back(IndexInterval(start, lastns + 1)); //non-empty string
					else itvlist.push_back(IndexInterval(0u, 0u)); //empty string
					start = lastns = npos;
					limit--;
				}
				else lastns = i; //is non-space non-separator
			}
			else if (start != npos && limit > 1 && is_one_of_x(str[i], cset, clen))
			{
				//is space separator and has non-empty string before 
				itvlist.push_back(IndexInterval(start, lastns + 1));
				start = lastns = npos;
				limit--;
			}
		}
		//last section
		if (start == npos) itvlist.push_back(IndexInterval(0u, 0u)); //last empty string
		else if (lastns != npos)itvlist.push_back(IndexInterval(start, lastns + 1)); //last non-space string
		else itvlist.push_back(IndexInterval(start, length)); //last string
		return itvlist;
	}

	static inline std::vector<IndexInterval> split_x(const CharType* str, const size_t length, 
		const CharType* cset, size_t limit = SIZE_MAX)
	{
		constexpr size_t npos = std_string_npos();

		std::vector<IndexInterval> itvlist;
		size_t clen = strlen_with_type(cset);
		size_t start = npos, lastns = npos;
		for (size_t i = 0; i < length; i++)
		{
			if (start == npos) start = i; //is start
			if (limit > 1 && is_one_of_x(str[i], cset, clen)) //is separator
			{
				if (lastns != npos) itvlist.push_back(IndexInterval(start, lastns + 1)); //non-empty string
				else itvlist.push_back(IndexInterval(0u, 0u)); //empty string
				start = lastns = npos;
				limit--;
			}
			else lastns = i; //is non-separator
		}
		//last section
		if (start == npos) itvlist.push_back(IndexInterval(0u, 0u)); //last empty string
		else if (lastns != npos)itvlist.push_back(IndexInterval(start, lastns + 1)); //last non-space string
		else itvlist.push_back(IndexInterval(start, length)); //last string
		return itvlist;
	}

	static inline std::vector<IndexInterval> split_nsstr_x(const CharType* str, const size_t length, size_t limit = SIZE_MAX)
	{
		constexpr size_t npos = std_string_npos();

		std::vector<IndexInterval> itvlist;
		size_t start = npos, lastns = npos;
		for (size_t i = 0; i < length; i++)
		{
			if (!is_space_char(str[i])) //is non-space
			{
				if (start == npos) start = i; //is non-space start
				lastns = i; //mark last non-space
			}
			else if (start != npos && limit > 1)
			{
				//is space separator and has non-empty string before 
				itvlist.push_back(IndexInterval(start, lastns + 1));
				start = lastns = npos;
				limit--;
			}
		}
		//last section
		if (start != npos) itvlist.push_back(IndexInterval(start, lastns + 1));
		return itvlist;
	}

public:
	
	static inline IndexInterval trim(const CharType* str, const size_t sublen, const IndexInterval& subii)
	{
		return trim_x(str, std::min(strlen_with_type(str), sublen), subii);
	}
	static inline IndexInterval trim(const CharType* str, const IndexInterval& subii)
	{
		return trim_x(str, strlen_with_type(str), subii);
	}
	
	static inline IndexInterval trim(const std::basic_string<CharType>& str, const size_t sublen, const IndexInterval& subii)
	{
		return trim_x(str.c_str(), std::min(str.size(), sublen), subii);
	}
	static inline IndexInterval trim(const std::basic_string<CharType>& str, const IndexInterval& subii)
	{
		return trim_x(str.c_str(), str.size(), subii);
	}

	static inline IndexInterval trim(const CharType* str, const size_t sublen)
	{
		size_t len = std::min(strlen_with_type(str), sublen);
		return trim_x(str, len, IndexInterval(0u, len));
	}
	static inline IndexInterval trim(const CharType* str)
	{
		size_t len = strlen_with_type(str);
		return trim_x(str, len, IndexInterval(0u, len));
	}

	static inline IndexInterval trim(const std::basic_string<CharType>& str, const size_t sublen)
	{
		size_t len = std::min(str.size(), sublen);
		return trim_x(str.c_str(), len, IndexInterval(0u, len));
	}
	static inline IndexInterval trim(const std::basic_string<CharType>& str)
	{
		size_t len = str.size();
		return trim_x(str.c_str(), len, IndexInterval(0u, len));
	}

	static inline std::vector<IndexInterval> split_trim(const CharType* str, const size_t sublen,
		const CharType* cset, const size_t limit = SIZE_MAX)
	{
		return split_trim_x(str, std::min(strlen_with_type(str), sublen), cset, limit);
	}
	static inline std::vector<IndexInterval> split_trim(const CharType* str, const CharType* cset, const size_t limit = SIZE_MAX)
	{
		return split_trim_x(str, strlen_with_type(str), cset, limit);
	}

	static inline std::vector<IndexInterval> split_trim(const std::basic_string<CharType>& str,const size_t sublen, 
		const CharType* cset, const size_t limit = SIZE_MAX)
	{
		return split_trim_x(str.c_str(), std::min(str.size(), sublen), cset, limit);
	}
	static inline std::vector<IndexInterval> split_trim(const std::basic_string<CharType>& str, 
		const CharType* cset, const size_t limit = SIZE_MAX)
	{
		return split_trim_x(str.c_str(), str.size(), cset, limit);
	}

	static inline std::vector<IndexInterval> split(const CharType* str, const size_t sublen,
		const CharType* cset, const size_t limit = SIZE_MAX)
	{
		return split_x(str, std::min(strlen_with_type(str), sublen), cset, limit);
	}
	static inline std::vector<IndexInterval> split(const CharType* str, const CharType* cset, const size_t limit = SIZE_MAX)
	{
		return split_x(str, strlen_with_type(str), cset, limit);
	}

	static inline std::vector<IndexInterval> split(const std::basic_string<CharType>& str, const size_t sublen,
		const CharType* cset, const size_t limit = SIZE_MAX)
	{
		return split_x(str.c_str(), std::min(str.size(), sublen), cset, limit);
	}
	static inline std::vector<IndexInterval> split(const std::basic_string<CharType>& str, 
		const CharType* cset, const size_t limit = SIZE_MAX)
	{
		return split_x(str.c_str(), str.size(), cset, limit);
	}

	static inline std::vector<IndexInterval> split_nsstr(const CharType* str, const size_t sublen, const size_t limit)
	{
		return split_nsstr_x(str, std::min(strlen_with_type(str), sublen), limit);
	}
	static inline std::vector<IndexInterval> split_nsstr(const CharType* str, const size_t limit = SIZE_MAX)
	{
		return split_nsstr_x(str, strlen_with_type(str), limit);
	}

	static inline std::vector<IndexInterval> split_nsstr(const std::basic_string<CharType>& str, const size_t sublen, const size_t limit)
	{
		return split_nsstr_x(str.c_str(), std::min(str.size(), sublen), limit);
	}
	static inline std::vector<IndexInterval> split_nsstr(const std::basic_string<CharType>& str, const size_t limit = SIZE_MAX)
	{
		return split_nsstr_x(str.c_str(), str.size(), limit);
	}
};