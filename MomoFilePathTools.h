#pragma once
#include <string>

namespace MomoFilePathTools
{
	//Function: Find the current weakly canonical relative path, ignore case.
	//Note: The path must be expected to be located under the current directory.
	extern bool fix_relative_file_path(std::wstring& target, bool printerror = true);

	//Function: Get the raw parent path copy if present, otherwise, get the empty path.
	extern std::wstring get_raw_parent_path(const std::wstring& target);

	//Function: Find the best matched correct path, might ignore case.
	//Note: The path must be non space fixed relative path.
	extern bool find_correct_file_path(std::wstring& target, bool non_directory, bool non_regular_file, bool printerror = true);
	
	//Function: Find the best matched correct non directory file path, might ignore case.
	//Note: The path must be non space fixed relative path.
	inline bool find_correct_file_path(std::wstring& target, bool printerror = true)
	{
		return find_correct_file_path(target, true, false, printerror);
	};

	//Function: Find the best matched correct directory path, might ignore case.
	//Note: The path must be non space fixed relative path.
	inline bool find_correct_directory_path(std::wstring& target, bool printerror = true)
	{
		return find_correct_file_path(target, false, true, printerror);
	};

	//Function: Find the best matched correct file or directory path, might ignore case.
	//Note: The path must be non space fixed relative path.
	inline bool find_correct_directory_or_file_path(std::wstring& target, bool printerror = true )
	{
		return find_correct_file_path(target, false, false, printerror);
	};

	extern int wcsmbscmp_63(const wchar_t* wcs, const char* mbs);
	extern int wcsmbsicmp_63(const wchar_t* wcs, const char* mbs);
	extern int wcsmbscmp_255(const wchar_t* wcs, const char* mbs);
	extern int wcsmbsicmp_255(const wchar_t* wcs, const char* mbs);
	extern int wcsmbscmp(const wchar_t* wcs, const char* mbs);
	extern int wcsmbsicmp(const wchar_t* wcs, const char* mbs);
}