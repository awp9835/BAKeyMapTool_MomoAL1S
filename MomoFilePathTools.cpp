#include "MomoStringTools.h"
#include "MomoFilePathTools.h"
#include <iostream>

#if __cplusplus >= 201703L || _MSVC_LANG > 201402L
	#define HAS_CPP_FILESYSTEM_CPP17
#endif

#ifdef HAS_CPP_FILESYSTEM_CPP17
	#include <filesystem>
	namespace stdfs = std::filesystem; 
	#define HAS_CPP_FILESYSTEM_RECURSIVE_ADVANCED
#else 
	#ifdef _WIN32
	#define _SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING
	#endif
	#include <experimental/filesystem>
	namespace stdfs = std::experimental::filesystem;
	#ifdef _GLIBCXX_EXPERIMENTAL_FILESYSTEM
	#define HAS_CPP_FILESYSTEM_RECURSIVE_ADVANCED
	#endif
#endif

namespace MomoFilePathTools
{
	constexpr const wchar_t* ErrorExternalPath = L"Error - Unsafe external file path";
	constexpr const wchar_t* ErrorIllegalPath = L"Error - Illegal file path";
	constexpr const wchar_t* ErrorFileNotFound = L"Error - File not found or type undesired";
	constexpr const wchar_t* ErrorCannotOpenDir = L"Error - Cannot open directory (This or parent, or piblings)";

	inline static void output_error(const wchar_t* lead, const std::wstring& str)
	{
		auto trstr = MomoStringTools<wchar_t>::trim(str);
		std::wstring str2 = str.substr(trstr.first, trstr.second - trstr.first);
		std::wcerr << lead << L": " << str2 << std::endl;
	}

#ifdef _WIN32
	#pragma warning(disable:4996)
#else
	#define _wcsicmp wcscasecmp
	#define _wcsnicmp wcsncasecmp
#endif
	
	int wcsmbscmp_63(const wchar_t* wcs, const char* mbs)
	{
		constexpr size_t sizemax = 0x40;
		wchar_t wcs2[sizemax];
		wmemset(wcs2, 0, sizemax);
		mbstowcs(wcs2, mbs, sizemax);
		return wcscmp(wcs, wcs2);
	}
	int wcsmbsicmp_63(const wchar_t* wcs, const char* mbs)
	{
		constexpr size_t sizemax = 0x40;
		wchar_t wcs2[sizemax];
		wmemset(wcs2, 0, sizemax);
		mbstowcs(wcs2, mbs, sizemax);
		return _wcsicmp(wcs, wcs2);
	}
	int wcsmbscmp_255(const wchar_t* wcs, const char* mbs)
	{
		constexpr size_t sizemax = 0x100;
		wchar_t wcs2[sizemax];
		wmemset(wcs2, 0, sizemax);
		mbstowcs(wcs2, mbs, sizemax);
		return wcscmp(wcs, wcs2);
	}
	int wcsmbsicmp_255(const wchar_t* wcs, const char* mbs)
	{
		constexpr size_t sizemax = 0x100;
		wchar_t wcs2[sizemax];
		wmemset(wcs2, 0, sizemax);
		mbstowcs(wcs2, mbs, sizemax);
		return _wcsicmp(wcs, wcs2);
	}
	int wcsmbscmp(const wchar_t* wcs, const char* mbs)
	{
		size_t lenmax = mbstowcs(nullptr, mbs, 0);
		if(lenmax == (size_t)(-1)) return -1;
		else if (lenmax < 0x40) return wcsmbscmp_63(wcs, mbs);
		else if (lenmax < 0x100) return wcsmbscmp_255(wcs, mbs);
		auto vct = std::vector<wchar_t>(lenmax + 1, 0);
		wchar_t* wcs2 = vct.data();
		mbstowcs(wcs2, mbs, lenmax + 1);
		return wcscmp(wcs, wcs2);
	}
	int wcsmbsicmp(const wchar_t* wcs, const char* mbs)
	{
		size_t lenmax = mbstowcs(nullptr, mbs, 0);
		if(lenmax == (size_t)(-1)) return -1;
		else if (lenmax < 0x40) return wcsmbsicmp_63(wcs, mbs);
		else if (lenmax < 0x100) return wcsmbsicmp_255(wcs, mbs);
		auto vct = std::vector<wchar_t>(lenmax + 1, 0);
		wchar_t* wcs2 = vct.data();
		mbstowcs(wcs2, mbs, lenmax + 1);
		return _wcsicmp(wcs, wcs2);
	}

#ifdef _WIN32
	#pragma warning(default:4996)
#endif

	bool fix_relative_file_path(std::wstring& target, bool printerror)
	{
		stdfs::path cpath = stdfs::current_path(), tpath {target};
		//weakly canonical absolute path
		try
		{
			tpath = stdfs::absolute(tpath);
		#ifdef HAS_CPP_FILESYSTEM_CPP17
			tpath = stdfs::weakly_canonical(tpath);
		#else
			stdfs::path canopath;
			auto titer = tpath.begin();
			while (titer != tpath.end())
			{
				if (titer->wstring() == L".." && canopath.has_parent_path()) canopath = canopath.parent_path(); 
				else if (titer->wstring() != L".") canopath /= titer->wstring();
				++titer;
			}
			tpath = canopath;
		#endif
		}
		catch (const stdfs::filesystem_error&)
		{
			if (printerror) output_error(ErrorExternalPath, target); 
			return false;
		}

		//get relative path
		auto citer = cpath.begin(), titer = tpath.begin();
		while (true)
		{
			if (titer == tpath.end() || titer->wstring() == L"")
			{
				if (printerror) output_error(ErrorIllegalPath, target); 
				return false;
			}
			if (citer == cpath.end() || citer->wstring() == L"") break;
			std::wstring cpathws = citer->wstring(), tpathws = titer->wstring();
			if (_wcsicmp(cpathws.c_str(), tpathws.c_str()) != 0) // *citer !~= *titer
			{
				if (printerror) output_error(ErrorExternalPath, target); 
				return false;
			}
			++citer; ++titer;
		}
		stdfs::path rpath {*titer}; ++titer;
		while (titer != tpath.end()) { rpath /= stdfs::path(*titer); ++titer; }
		target = rpath.wstring(); return true;
	}

	std::wstring get_raw_parent_path(const std::wstring& target)
	{
		return stdfs::path(target).parent_path().wstring();
	}

	bool find_correct_file_path(std::wstring& target, bool non_directory, bool non_regular_file, bool printerror)
	{
		stdfs::path tpath {target};
		if (stdfs::exists(tpath))
		{
			if ((!non_regular_file && !non_directory)
				|| (!non_regular_file && stdfs::is_regular_file(tpath)) 
				|| (!non_directory && stdfs::is_directory(tpath))
			) return true;
		#ifdef _WIN32
			else 
			{
				if (printerror) output_error(ErrorFileNotFound, target); 
				return false; 
			}
		#endif
		}

		std::wstring tpathws = tpath.wstring(), candidate;
		size_t maxscore = 0;
		//inner function
		auto renew_path_by_score = [&tpathws, &candidate, &maxscore](const std::wstring& newpathws)
			{
				const size_t len = std::min(tpathws.size(), newpathws.size());
				size_t score = len;
				for (size_t i = 0; i < len; i++) if (towlower(tpathws[i]) != towlower(newpathws[i])) { score = i + 1; break; }		
				if (score > maxscore) { maxscore = score; candidate = newpathws; }
			};
		//find candidate
		try 
		{
			for ( 
			#ifdef HAS_CPP_FILESYSTEM_RECURSIVE_ADVANCED
				auto iter = stdfs::recursive_directory_iterator(L"./", stdfs::directory_options::skip_permission_denied);
			#else
				auto iter = stdfs::recursive_directory_iterator(L"./");
			#endif	
				iter != stdfs::recursive_directory_iterator(); ++iter)
			{
				stdfs::path epath = iter->path();
				std::wstring epathws = epath.wstring().erase(0, 2), ext = epath.extension().wstring();
				size_t tlen = tpathws.size(), elen = epathws.size();
				if (tlen > elen)
				{
				#ifdef HAS_CPP_FILESYSTEM_RECURSIVE_ADVANCED
					if (_wcsnicmp(tpathws.c_str(), epathws.c_str(), elen) != 0) iter.disable_recursion_pending();
				#endif
					continue;
				}
				else if (tlen == elen)
				{
					if (_wcsicmp(tpathws.c_str(), epathws.c_str()) == 0 
						&& ((!non_regular_file && !non_directory)
							|| (!non_regular_file && stdfs::is_regular_file(epath))
							|| (!non_directory && stdfs::is_directory(epath))
					)) renew_path_by_score(epathws);
				}
				else // tlen < elen
				{
					if (!non_regular_file && tlen + ext.size() == elen
						&& _wcsnicmp(tpathws.c_str(), epathws.c_str(), tlen) == 0
						&& stdfs::is_regular_file(epath)
						) renew_path_by_score(epathws);
				}	
				#ifdef HAS_CPP_FILESYSTEM_RECURSIVE_ADVANCED
				if(tlen <= elen) iter.disable_recursion_pending();
				#endif
			}
		}
		catch (const stdfs::filesystem_error&)
		{
			if (printerror) output_error(ErrorCannotOpenDir, target); 
			return false;
		}

		if (candidate.empty()) 
		{ 
			if (printerror) output_error(ErrorFileNotFound, target); 
			return false; 
		}
		target = candidate; return true;
	}
}