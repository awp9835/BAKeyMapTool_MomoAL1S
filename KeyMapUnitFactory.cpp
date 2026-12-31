#include "KeyMapUnitFactory.h"
#include "AL1SKei.h"
#include "KeyMapUnit.h"
#include "SpecificKeyMapUnit.h"
#include "MomoFilePathTools.h"
#include <sstream>
#include <fstream>
#include <iostream>
#include <cstdio>

#ifdef min
#undef min
#endif
#include "MomoStringTools.h"

static_assert(AL1SKei::Token_Set  == KeyMapUnit::Token_Set, "Inconsistent Tokens.");
static_assert(AL1SKei::TokenSeparatorOutput  == KeyMapUnit::TokenSeparatorOutput, "Inconsistent Tokens.");
static_assert(AL1SKei::ArraySeparatorOutput  == KeyMapUnit::ArraySeparatorOutput, "Inconsistent Tokens.");

#ifndef _WIN32
#define _wcsicmp wcscasecmp
#define _wcsnicmp wcsncasecmp
#endif

#if __cplusplus >= 201703L || _MSVC_LANG > 201402L
	#include <filesystem>
	namespace stdfs = std::filesystem; 
#else 
	#ifdef _WIN32
	#define _SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING
	#endif
	#include <experimental/filesystem>
	namespace stdfs = std::experimental::filesystem;
#endif
#include <cmath>

namespace KeyMapUnitFactoryNameSpace
{
	constexpr const wchar_t* ErrorCannotOpenFile = L"Error - Cannot open file";
	constexpr const wchar_t* WarningAlreadyIncluded = L"Warning - Already included file";
	constexpr const wchar_t* ErrorAlreadyIncluded = L"Error - Already included file";

	constexpr const wchar_t* HintInTheFile = L"In the file";
	constexpr const wchar_t* WarningNoInfo = L"Warning";
	constexpr const wchar_t* ErrorNoInfo = L"Error";
	constexpr const wchar_t* WarningComment = L"Warning - Comment or unknown line";
	constexpr const wchar_t* ErrorInvalidParams = L"Error - Invalid parameters";
	constexpr const wchar_t* ErrorInvalidMismatched = L"Error - Invalid or mismatched token";
	constexpr const wchar_t* ErrorInvalidRealize = L"Error - Invalid realization";
	constexpr const wchar_t* ErrorInvalidNesting = L"Error - Invalid nesting";

	constexpr const wchar_t* TokenSeparatorSet = L":：";
	constexpr const wchar_t* ArraySeparatorSet = L",，";

	constexpr int NoFlag = 0;
	constexpr int SucceedFlag = 0;
	constexpr int MakeMacroFlag = 1;
	constexpr int EndMacroFlag = 2;
	constexpr int IncludeFileFlag = 3;
	constexpr int MasterControlFlag = 4;
	constexpr int CommentLineFlag = 5;

	constexpr int WarningNoInfoFlag = -1;
	constexpr int ErrorNoInfoFlag = -2;
	constexpr int WarningCommentFlag = -3;
	constexpr int ErrorInvalidParamsFlag = -4;
	constexpr int ErrorInvalidMismatchedFlag = -5;
	constexpr int ErrorInvalidRealizeFlag = -6;
	constexpr int ErrorInvalidNestingFlag = -7;

	inline static void output_error_line(const wchar_t* lead, const std::wstring& str, int linepos = -1)
	{
		auto trstr = MomoStringTools<wchar_t>::trim(str);
		std::wstring str2 = str.substr(trstr.first, trstr.second - trstr.first);
		if (linepos != -1) std::wcerr << lead << L", on the line " << linepos << L" -> " << str2 << std::endl;
		else std::wcerr << lead << L" -> " << str2 << std::endl;
	}

	constexpr const int InfileFlagList[] =
	{
		WarningNoInfoFlag, ErrorNoInfoFlag, WarningCommentFlag,
		ErrorInvalidParamsFlag, ErrorInvalidMismatchedFlag, ErrorInvalidRealizeFlag, ErrorInvalidNestingFlag
	};
	constexpr const wchar_t* const InfileInfoList[] =
	{
		WarningNoInfo, ErrorNoInfo, WarningComment,
		ErrorInvalidParams, ErrorInvalidMismatched, ErrorInvalidRealize, ErrorInvalidNesting
	};

	static_assert(sizeof(InfileFlagList) / sizeof(InfileFlagList[0]) == sizeof(InfileInfoList) / sizeof(InfileInfoList[0]),
		"InfileFlagList[A], InfileInfoList[B], A == B : false");

	inline static int wcsasicmp(const wchar_t* wcstr, const char* astr)
	{
		while(*wcstr != 0 && *astr != 0)
		{
			int delta = (int) (*wcstr - (wchar_t)*astr);
			if (delta == 0 || (std::abs(delta) == 0x20 && iswalpha(*wcstr) && isalpha(*astr)))
			{
				wcstr++; astr++; 
				continue;
			}
			else return delta;
		}
		return (int) (*wcstr - (wchar_t)*astr);
	}
	inline static int wcsasnicmp(const wchar_t* wcstr, const char* astr, size_t nchar)
	{
		while(nchar != 0 && *wcstr != 0 && *astr != 0)
		{
			int delta = (int)towlower(*wcstr) - tolower(*astr);
			if (delta == 0)
			{
				wcstr++; astr++; nchar--;
				continue;
			}
			else return delta;
		}
		return (nchar != 0) ? (int)towlower(*wcstr) - tolower(*astr) : 0;
	}
};

using namespace KeyMapUnitFactoryNameSpace;

std::vector<KeyMapUnit*> KeyMapUnitFactory::parseFile_x(const std::wstring& path, KeyMapUnit** macrorec)
{
	std::wstring rpath = path;
	if (!MomoFilePathTools::fix_relative_file_path(rpath)) return std::vector<KeyMapUnit*>();
	if (!MomoFilePathTools::find_correct_file_path(rpath)) return std::vector<KeyMapUnit*>();
	for (auto& elem : AlreadyIncludedFiles)
	{
		if (_wcsicmp(elem.c_str(), rpath.c_str()) == 0)
		{
			output_error_line((macrorec[0] == nullptr) ? WarningAlreadyIncluded : ErrorAlreadyIncluded, rpath);
			return std::vector<KeyMapUnit*>();
		}
	}
	for (auto& elem : AntiIncludeRecursion)
	{
		if (_wcsicmp(elem.c_str(), rpath.c_str()) == 0)
		{
			output_error_line(ErrorAlreadyIncluded, rpath);
			return std::vector<KeyMapUnit*>();
		}
	}
	if (macrorec[0] == nullptr) AlreadyIncludedFiles.emplace_back(rpath);
	AntiIncludeRecursion.emplace_back(rpath);
	std::vector<KeyMapUnit*> vecresult = this->parseFile_fixed(rpath, macrorec);
	AntiIncludeRecursion.pop_back();
	return vecresult;
}

std::vector<KeyMapUnit*> KeyMapUnitFactory::parseFile_x(const std::wstring &rpath)
{
	AntiIncludeRecursion.clear();
	//macrorec: recode KeyMapUnits about macro create and match, 0:current, 1:CursorSave 2:TimerStart
	KeyMapUnit* macrorec[3] = { nullptr, nullptr, nullptr};
	std::vector<KeyMapUnit*> retvec = this->parseFile_x(rpath, macrorec);
	if(macrorec[0] != nullptr) retvec.push_back(macrorec[0]);
	return retvec;
}

std::vector<KeyMapUnit*> KeyMapUnitFactory::parseFile_fixed(const std::wstring &rpath, KeyMapUnit** macrorec)
{
	//macrorec: recode KeyMapUnits about macro create and match, 0:current, 1:CursorSave 2:TimerStart
	std::vector<KeyMapUnit*> unitlist;
	stdfs::path thepath{rpath};
	std::wifstream fist{thepath};
	if (fist.is_open())
	{
		int linecnt = 0;
		std::wstring linestr;
		while (!std::getline(fist, linestr).fail())
		{ 
			int flag = NoFlag; linecnt++;
			if (linecnt == 1 && linestr.size() >=1 && linestr[0] == 0xfeff) linestr[0] = L' '; //Remove Unicode BOM
			KeyMapUnit* tempo = this->parseLine_x(linestr, flag, macrorec);
			if (tempo != nullptr)
			{
				if(flag != MakeMacroFlag) 
				{
					if (macrorec[0] == nullptr) unitlist.push_back(tempo);
					else static_cast<PressHoldMacroMapUnit*>(macrorec[0])->addNextMapUnit(tempo);
				}
				else if (macrorec[0] == nullptr)
				{
					macrorec[0] = tempo;
					macrorec[1] = macrorec[2] = nullptr;
				}
				else 
				{ 
					delete tempo; 
					output_error_line(HintInTheFile, rpath);
					output_error_line(ErrorInvalidNesting, linestr, linecnt); 
				} 
			}
			else switch (flag)
			{
			case SucceedFlag: break;
			case EndMacroFlag: 
				if (macrorec[0] != nullptr)
				{ 
					unitlist.push_back(macrorec[0]);
					macrorec[0] = nullptr;
				}
				else 
				{
					output_error_line(HintInTheFile, rpath);
					output_error_line(ErrorInvalidMismatched, linestr, linecnt);
				}
				break;
			case IncludeFileFlag:
				{
					std::vector<KeyMapUnit*> subunits = this->parseIncludeLine_x(rpath, linestr, macrorec);
					if(macrorec[0] == nullptr)
					{
						unitlist.reserve(unitlist.size() + subunits.size());
						unitlist.insert(unitlist.end(), subunits.begin(), subunits.end());
					}
					else static_cast<PressHoldMacroMapUnit*>(macrorec[0])->addMultipleMapUnit(subunits);
				} 
				break;
			case MasterControlFlag:
				if(!this->parseMasterControlLine_x(linestr)) 
				{
					output_error_line(HintInTheFile, rpath);
					output_error_line(ErrorInvalidParams, rpath);
				}
				break;
			default:
				for(size_t i = 0; i < sizeof(InfileFlagList) / sizeof(InfileFlagList[0]); i++) 
				{
					if(flag == InfileFlagList[i]) 
					{
						output_error_line(HintInTheFile, rpath);
						output_error_line(InfileInfoList[i], linestr, linecnt);
					}
				} 
				break;
			};
		}
		fist.close();
	}
	else output_error_line(ErrorCannotOpenFile, rpath);
	return unitlist;
}

std::vector<KeyMapUnit*> KeyMapUnitFactory::parseIncludeLine_x(const std::wstring& oldrpath, const std::wstring &line, KeyMapUnit** macrorec)
{
	//macrorec: recode KeyMapUnits about macro create and match, 0:current, 1:CursorSave 2:TimerStart
	auto len = line.size();
	for(size_t i = 0; i + 1 < len; i++) if(line[i] == (wchar_t)'/' && line[i + 1] == (wchar_t)'/') { len = i; break;}
	auto parts = MomoStringTools<wchar_t>::split_trim(line, len, TokenSeparatorSet, 2);
	if (parts.size() == 2)
	{
		std::wstring filepath = line.substr(parts[1].first, parts[1].second - parts[1].first);
		std::wstring nearpath = MomoFilePathTools::get_raw_parent_path(oldrpath).append(L"/").append(filepath);
		if (MomoFilePathTools::fix_relative_file_path(nearpath, false) && MomoFilePathTools::find_correct_file_path(nearpath, false))
		{
			return this->parseFile_x(nearpath, macrorec);
		}
		else return this->parseFile_x(filepath, macrorec);
	}
	else return std::vector<KeyMapUnit*>();
}
namespace KeyMapUnitFactorySpecific
{
	static inline int WIQueryKeyCode(const wchar_t* line, const MomoStringTools<wchar_t>::IndexInterval &subitv)
	{
		size_t len = subitv.second - subitv.first;
		std::vector<char> str = std::vector<char>(len + 1);
		for(size_t i = 0; i < len; i++) 
		{
			wchar_t wc = line[i + subitv.first];
			if ((wc & 0xff00) == 0) str[i] = (char) wc; 
			else return 0;
		}
		str[len] = 0;
		return KeyMapUnit::queryKeyCode(str.data());
	}
	static inline size_t WGetDoubles(double* dbarr, size_t maxcount, 
		const wchar_t* line, const MomoStringTools<wchar_t>::IndexInterval &subitv)
	{
		auto base = line + subitv.first;
		auto args = MomoStringTools<wchar_t>::split_trim(base, subitv.second - subitv.first, ArraySeparatorSet, maxcount);
		auto count = args.size();
		for(size_t i = 0; i < count; i++) 
		{
			std::wstring sub{base + args[i].first, args[i].second - args[i].first}; 
			double d = std::wcstod(sub.c_str(), nullptr);
			if(std::isfinite(d)) dbarr[i] = d; 
			else return i;
		}
		return count;
	}
	static inline bool TokenAEqualsWI(const char* token, 
		const wchar_t* line, const MomoStringTools<wchar_t>::IndexInterval &subitv)
	{
		return subitv.second - subitv.first == strlen(token)
		 && wcsasnicmp(line + subitv.first, token, subitv.second - subitv.first) == 0;
	}
	static inline bool TokenALeadsWI(const char* token, 
		const wchar_t* line, const MomoStringTools<wchar_t>::IndexInterval &subitv)
	{
		size_t lentk = strlen(token), len = subitv.second - subitv.first;
		if(lentk <= len) return wcsasnicmp(line + subitv.first, token, lentk) == 0;
		else return false;
	}

	constexpr const size_t LineTokensLimit = 16u;
	constexpr const size_t ParseParametersLimit = 8u;


	constexpr const char* const SpecificTokenList[] =
	{
	//IndexOfKeyPress
			KeyPressMapUnit::BasicSpecificName,
			KeyDownMapUnit::BasicSpecificName,
			KeyUpMapUnit::BasicSpecificName,
			KeyHoldMapUnit::BasicSpecificName,
	//IndexOfMouseClick
			MouseClickMapUnit::BasicSpecificName,
			MousePressMapUnit::BasicSpecificName,
			MouseDownMapUnit::BasicSpecificName,
			MouseUpMapUnit::BasicSpecificName,
			MouseHoldMapUnit::BasicSpecificName,
			MouseMoveMapUnit::BasicSpecificName,
			WheelScrollMapUnit::BasicSpecificName,
	//IndexOfClickAt
			MouseClickAtMapUnit::BasicSpecificName,
			MousePressAtMapUnit::BasicSpecificName,
			MouseClickAtMapUnit::CombinedRestoreName,
			MousePressAtMapUnit::CombinedRestoreName,
	//IndexOfSwipe
			MouseSwipeToMapUnit::BasicSpecificName,
			MouseSwipeToMapUnit::CombinedRestoreName,
			MouseSwipeFromMapUnit::BasicSpecificName,
			MouseSwipeBetweenMapUnit::BasicSpecificName,
			MouseSwipeBetweenMapUnit::CombinedRestoreName,
	//IndexOfMash
			LongPressMashMapUnit::BasicSpecificName,
			AutoMashMapUnit::BasicSpecificName,
	//IndexOfMacro
			PressHoldMacroMapUnit::BasicSpecificName,
			AutoMacroMapUnit::BasicSpecificName,
	//IndexOfLoopStart
			MacroLoopStart::BasicSpecificName,
	//IndexOfLoopEnd
			MacroLoopEnd::BasicSpecificName,
			MacroLoopUntilRelease::BasicSpecificName,
	//IndexOfSleepTimer
			SleepMapUnit::BasicSpecificName,
			TimerStart::BasicSpecificName,
			TimerBlock::BasicSpecificName,
	//IndexOfCursorSave
			CursorSave::BasicSpecificName,
			CursorLoad::BasicSpecificName
	};
	constexpr size_t IndexOfKeyPress = 0;
	constexpr size_t IndexOfMouseClick = IndexOfKeyPress + 4;
	constexpr size_t IndexOfClickAt = IndexOfMouseClick + 7;
	constexpr size_t IndexOfSwipe = IndexOfClickAt + 4;
	constexpr size_t IndexOfMash = IndexOfSwipe + 5;
	constexpr size_t IndexOfMacro = IndexOfMash + 2;
	constexpr size_t IndexOfLoopStart = IndexOfMacro + 2;
	constexpr size_t IndexOfLoopEnd = IndexOfLoopStart + 1;
	constexpr size_t IndexOfSleepTimer = IndexOfLoopEnd + 2;
	constexpr size_t IndexOfCursorSave = IndexOfSleepTimer + 3;
	static_assert(SpecificTokenList[IndexOfKeyPress] == KeyPressMapUnit::BasicSpecificName, "SpecificTokenList: Update IndexOfKeyPress!");
	static_assert(SpecificTokenList[IndexOfMouseClick] == MouseClickMapUnit::BasicSpecificName, "SpecificTokenList: Update IndexOfMouseClick!");
	static_assert(SpecificTokenList[IndexOfClickAt] == MouseClickAtMapUnit::BasicSpecificName, "SpecificTokenList: Update IndexOfClickAt!");
	static_assert(SpecificTokenList[IndexOfSwipe] == MouseSwipeToMapUnit::BasicSpecificName, "SpecificTokenList: Update IndexOfSwipe!");
	static_assert(SpecificTokenList[IndexOfMash] == LongPressMashMapUnit::BasicSpecificName, "SpecificTokenList: Update IndexOfMash!");
	static_assert(SpecificTokenList[IndexOfMacro] == PressHoldMacroMapUnit::BasicSpecificName, "SpecificTokenList: Update IndexOfMacro!");
	static_assert(SpecificTokenList[IndexOfLoopStart] == MacroLoopStart::BasicSpecificName, "SpecificTokenList: Update IndexOfLoopStart!");
	static_assert(SpecificTokenList[IndexOfLoopEnd] == MacroLoopEnd::BasicSpecificName, "SpecificTokenList: Update IndexOfLoopEnd!");
	static_assert(SpecificTokenList[IndexOfSleepTimer] == SleepMapUnit::BasicSpecificName, "SpecificTokenList: Update IndexOfSleepTimer!");
	static_assert(SpecificTokenList[IndexOfCursorSave] == CursorSave::BasicSpecificName, "SpecificTokenList: Update IndexOfCursorSave!");

	constexpr auto SpecificTokenListSize = sizeof(SpecificTokenList) / sizeof(SpecificTokenList[0]);
	constexpr auto MouseButtonLeadTokenSize = sizeof(MouseButtonLeadToken) / sizeof(MouseButtonLeadToken[0]);
	constexpr auto KeyClickButtonLeadTokenSize = sizeof(KeyClickButtonLeadToken) / sizeof(KeyClickButtonLeadToken[0]);

	static_assert(MouseButtonLeadTokenSize == KeyClickButtonLeadTokenSize, "MouseButtonLeadTokenSize must == KeyClickButtonLeadTokenSize");

	static inline int GetSpecificUnitType(const wchar_t* line, MomoStringTools<wchar_t>::IndexInterval* &params, size_t &nparams, int &msbttype, int *prkeys)
	{
		if (nparams > 0) for (size_t i = 0; i < SpecificTokenListSize; i++)
		{
			if (TokenAEqualsWI(SpecificTokenList[i], line, params[0]))
			{
				params += 1; nparams -= 1;
				return (int)i;
			}
		}
		if (nparams > 0) for (size_t i = 0; i < SpecificTokenListSize; i++)
		{
			for (size_t j = 1u; j < MouseButtonLeadTokenSize; j++)
			{
				if (TokenALeadsWI(MouseButtonLeadToken[j], line, params[0]) && TokenAEqualsWI(SpecificTokenList[i], line,
					MomoStringTools<wchar_t>::IndexInterval(params[0].first + strlen(MouseButtonLeadToken[j]), params[0].second)))
				{
					msbttype = (int)j;
					params += 1; nparams -= 1;
					return (int)i;
				}
			}
		}
		if (nparams >= 2) for (size_t i = 0; i < SpecificTokenListSize; i++)
		{
			for (size_t j = 0; j < KeyClickButtonLeadTokenSize; j++)
			{
				if (TokenALeadsWI(KeyClickButtonLeadToken[j], line, params[0]) && TokenAEqualsWI(SpecificTokenList[i], line,
					MomoStringTools<wchar_t>::IndexInterval(params[0].first + strlen(KeyClickButtonLeadToken[j]), params[0].second)))
				{
					if ((prkeys[0] = WIQueryKeyCode(line, params[1])) != 0)
					{
						msbttype = (int)j;
						params += 2; nparams -= 2;
						return (int)i;
					}
				}
			}
		}
		return -1;
	}
	static inline int ParseParamsAndSetFlag(const wchar_t* line, MomoStringTools<wchar_t>::IndexInterval* &params, size_t &nparams,
		int unittype, int *prkeys, double* prnums)
	{
		//*See*/ SpecificTokenList;
		switch(unittype) //Parse params and set flag
		{
		case IndexOfKeyPress + 0: 
		case IndexOfKeyPress + 1: case IndexOfKeyPress + 2: 
			if (nparams != 1 || (prkeys[0] = WIQueryKeyCode(line, params[0])) == 0) return ErrorInvalidParamsFlag; //parse keycode
			break;
		case IndexOfKeyPress + 3:
			if (nparams != 2 || (prkeys[0] = WIQueryKeyCode(line, params[0])) == 0				//parse keycode
				|| WGetDoubles(prnums, 1, line, params[1]) != 1) return ErrorInvalidParamsFlag;  //parse time
			break;
		case IndexOfMouseClick + 0: case IndexOfMouseClick + 1: 
		case IndexOfMouseClick + 2: case IndexOfMouseClick + 3:
			if (nparams != 0) return ErrorInvalidParamsFlag; //noparam
			break;
		case IndexOfMouseClick + 4: case IndexOfMouseClick + 6: 
			if (nparams != 1 || WGetDoubles(prnums, 1, line, params[0]) != 1) return ErrorInvalidParamsFlag; //parse time/times
			break;
		case IndexOfMouseClick + 5: 
			if (nparams != 1 || WGetDoubles(prnums, 2, line, params[0]) != 2) return ErrorInvalidParamsFlag; //parse x,y
			break;

		case IndexOfClickAt + 0: case IndexOfClickAt + 1:
			if (nparams != 1 || WGetDoubles(prnums, 2, line, params[0]) != 2) return ErrorInvalidParamsFlag; //parse x,y
			break;
		case IndexOfClickAt + 2: case IndexOfClickAt + 3://1~2 params
			if(nparams < 1 || nparams > 2 || WGetDoubles(prnums, 2, line, params[0]) != 2) return ErrorInvalidParamsFlag; //parse x, y
			if (nparams == 1) prnums[2] = 0.0;  //default RestoreInterval
			else if(WGetDoubles(prnums + 2, 1, line, params[1]) != 1) return ErrorInvalidParamsFlag; //parse RestoreInterval
			break;

		case IndexOfSwipe + 0: case IndexOfSwipe + 2:
			if (nparams != 2 || WGetDoubles(prnums, 2, line, params[0]) != 2  //parse x, y
				|| WGetDoubles(prnums + 2, 1, line, params[1]) != 1) return ErrorInvalidParamsFlag; //parse SwipeInterval
			break;
		case IndexOfSwipe + 1: //2~3 params
			if (nparams < 2 || nparams > 3 || WGetDoubles(prnums, 2, line, params[0]) != 2  //parse x, y
				|| WGetDoubles(prnums + 2, 1, line, params[1]) != 1) return ErrorInvalidParamsFlag; //parse SwipeInterval
			if (nparams == 2) prnums[3] = 0.0;  //default RestoreInterval
			else if (WGetDoubles(prnums + 3, 1, line, params[2]) != 1) return ErrorInvalidParamsFlag; //parse RestoreInterval
			break;
		case IndexOfSwipe + 3:
			if (nparams != 3 || WGetDoubles(prnums, 2, line, params[0]) != 2  //parse x1, y1
				|| WGetDoubles(prnums + 2, 2, line, params[1]) != 2	//parse x2, y2
				|| WGetDoubles(prnums + 4, 1, line, params[2]) != 1) return ErrorInvalidParamsFlag; //parse SwipeInterval
			break;
		case IndexOfSwipe + 4: //3~4 params
			if (nparams < 3 || nparams > 4 || WGetDoubles(prnums, 2, line, params[0]) != 2  //parse x1, y1 //parse x2, y2
				|| WGetDoubles(prnums + 2, 2, line, params[1]) != 2
				|| WGetDoubles(prnums + 4, 1, line, params[2]) != 1) return ErrorInvalidParamsFlag;
			if (nparams == 3) prnums[5] = 0.0;  //default RestoreInterval
			else if (WGetDoubles(prnums + 5, 1, line, params[3]) != 1) return ErrorInvalidParamsFlag; //parse RestoreInterval
			break;

		case IndexOfMash + 0: case IndexOfMash + 1:
			if (nparams < 2) return ErrorInvalidParamsFlag; 
			if (params[0].second == params[0].first) *prnums = 0.0;
			else if (WGetDoubles(prnums, 1, line, params[0]) != 1) return ErrorInvalidParamsFlag; //parse MashInterval
			if (params[1].second == params[1].first) *(prnums + 1) = -1.0; //inf times
			else if (WGetDoubles(prnums + 1, 1, line, params[1]) != 1) return ErrorInvalidParamsFlag; //parse times
			params += 2; nparams -= 2;
			break;

		case IndexOfMacro + 0: case IndexOfMacro + 1: //macro start
			return MakeMacroFlag;
			break;
		case IndexOfLoopStart + 0:
			if (nparams == 0) prnums[0] = -1.0; //inf times
			else if (nparams != 1 || WGetDoubles(prnums, 1, line, params[0]) != 1) return ErrorInvalidParamsFlag; //parse times
			break;
		
		case IndexOfLoopEnd + 0: case IndexOfLoopEnd + 1:
		case IndexOfCursorSave + 0: case IndexOfCursorSave + 1:
		case IndexOfSleepTimer + 1:
			if (nparams != 0) return ErrorInvalidParamsFlag;
			break;
		case IndexOfSleepTimer: case IndexOfSleepTimer + 2: 
			if (nparams != 1 || WGetDoubles(prnums, 1, line, params[0]) != 1) return ErrorInvalidParamsFlag; //parse time
			break;
		default: 
			return WarningCommentFlag; 	
		}
		return SucceedFlag;
	}
	static inline KeyMapUnit* MakeKeyMapUnitObjectWithType(KeyMapUnitFactory* /*master_factory*/, int unittype, MouseButtonSubTypeEnum msbttype,
		int hotkey,	int* prkeys, double* prnums)
	{
		//*See*/ SpecificTokenList;
		switch (unittype)
		{
		case IndexOfKeyPress + 0: return new KeyPressMapUnit(hotkey, prkeys[0]);
		case IndexOfKeyPress + 1: return new KeyDownMapUnit(hotkey, prkeys[0]);
		case IndexOfKeyPress + 2: return new KeyUpMapUnit(hotkey, prkeys[0]);
		case IndexOfKeyPress + 3: return new KeyHoldMapUnit(hotkey, prkeys[0], (int)round(prnums[0]));

		case IndexOfMouseClick + 0: return new MouseClickMapUnit(hotkey, msbttype, prkeys[0]);
		case IndexOfMouseClick + 1: return new MousePressMapUnit(hotkey, msbttype, prkeys[0]);
		case IndexOfMouseClick + 2: return new MouseDownMapUnit(hotkey, msbttype, prkeys[0]);
		case IndexOfMouseClick + 3: return new MouseUpMapUnit(hotkey, msbttype, prkeys[0]);
		case IndexOfMouseClick + 4: return new MouseHoldMapUnit(hotkey, (int)round(prnums[0]), msbttype, prkeys[0]);
		case IndexOfMouseClick + 5: return new MouseMoveMapUnit(hotkey, prnums[0], prnums[1]);
		case IndexOfMouseClick + 6: return new WheelScrollMapUnit(hotkey, (int)round(prnums[0]));


		case IndexOfClickAt + 0: return new MouseClickAtMapUnit(hotkey, prnums[0], prnums[1], msbttype, -1, prkeys[0]);
		case IndexOfClickAt + 1: return new MousePressAtMapUnit(hotkey, prnums[0], prnums[1], msbttype, -1, prkeys[0]);
		case IndexOfClickAt + 2: return new MouseClickAtMapUnit(hotkey, prnums[0], prnums[1], msbttype, (int)round(prnums[2]), prkeys[0]);
		case IndexOfClickAt + 3: return new MousePressAtMapUnit(hotkey, prnums[0], prnums[1], msbttype, (int)round(prnums[2]), prkeys[0]);

		case IndexOfSwipe + 0: return new MouseSwipeToMapUnit(hotkey, prnums[0], prnums[1], msbttype, (int)round(prnums[2]), -1);
		case IndexOfSwipe + 1: return new MouseSwipeToMapUnit(hotkey, prnums[0], prnums[1], msbttype, (int)round(prnums[2]), (int)round(prnums[3]));
		case IndexOfSwipe + 2: return new MouseSwipeFromMapUnit(hotkey, prnums[0], prnums[1], msbttype, (int)round(prnums[2]));
		case IndexOfSwipe + 3: return new MouseSwipeBetweenMapUnit(hotkey, prnums[0], prnums[1], prnums[2], prnums[3], msbttype, (int)round(prnums[4]), -1);
		case IndexOfSwipe + 4: return new MouseSwipeBetweenMapUnit(hotkey, prnums[0], prnums[1], prnums[2], prnums[3], msbttype, (int)round(prnums[4]), (int)round(prnums[5]));

		case IndexOfMash + 0: return new LongPressMashMapUnit(nullptr, (int)round(prnums[0]), (int)round(prnums[1]));
		case IndexOfMash + 1: return new AutoMashMapUnit(nullptr, (int)round(prnums[0]), (int)round(prnums[1]));

		case IndexOfMacro + 0: return new PressHoldMacroMapUnit(hotkey);
		case IndexOfMacro + 1: return new AutoMacroMapUnit(hotkey);

		case IndexOfLoopStart + 0: return new MacroLoopStart((int)round(prnums[0]));

		case IndexOfLoopEnd + 0: return new MacroLoopEnd();
		case IndexOfLoopEnd + 1: return new MacroLoopUntilRelease();

		case IndexOfSleepTimer + 0: return new SleepMapUnit(hotkey, (int)round(prnums[0]));
		case IndexOfSleepTimer + 1: return new TimerStart(hotkey, nullptr);
		case IndexOfSleepTimer + 2: return new TimerBlock(hotkey, (int)round(prnums[0]), nullptr);
		
		case IndexOfCursorSave + 0: return new CursorSave(hotkey, nullptr);
		case IndexOfCursorSave + 1: return new CursorLoad(hotkey, nullptr);
		default: return nullptr;
		}
	}

	static inline KeyMapUnit* CreateSpecificKeyMapUnit(KeyMapUnitFactory* instance, int keycode, const wchar_t* line,
		MomoStringTools<wchar_t>::IndexInterval* params, size_t &nparams, int& retflag, KeyMapUnit** macrorec)
	{
		//macrorec: recode KeyMapUnits about macro create and match, 0:current, 1:CursorSave 2:TimerStart
		retflag = NoFlag;
		if (nparams == 0) return nullptr;
		int msbttype = 0, prkey = 0;
		int unittype = GetSpecificUnitType(line, params, nparams, msbttype, &prkey);	//params and nparams are references.
		if (unittype == -1) { retflag = WarningCommentFlag; return nullptr; }
		double prnums[ParseParametersLimit] = {0.0};
		retflag = ParseParamsAndSetFlag(line, params, nparams, unittype, &prkey, prnums);	//params and nparams are references.

		if (retflag == ErrorInvalidParamsFlag || retflag == WarningCommentFlag) return nullptr;

		KeyMapUnit* object = MakeKeyMapUnitObjectWithType(instance, unittype, (MouseButtonSubTypeEnum)msbttype, keycode, &prkey, prnums);
		if (nparams > 0 && (unittype == IndexOfMash || unittype == IndexOfMash + 1))
		{
			KeyMapUnit* subobj = CreateSpecificKeyMapUnit(instance, keycode, line, params, nparams, retflag, macrorec);
			if(subobj != nullptr) static_cast<LongPressMashMapUnit*>(object)->changeSubMapUnit(subobj);
			else 
			{
				delete object; object = nullptr;
				retflag = ErrorInvalidParamsFlag;
			}
		}
		if (unittype == IndexOfCursorSave && macrorec[0] != nullptr) macrorec[1] = object; //CursorSave
		if (unittype == IndexOfCursorSave + 1 && macrorec[0] != nullptr && macrorec[1] != nullptr) // CursorLoad match CursorSave 
		{
			static_cast<CursorLoad*>(object)->setMatchedObject(static_cast<CursorSave*>(macrorec[1]));
		}
		if (unittype == IndexOfSleepTimer + 1 && macrorec[0] != nullptr) macrorec[2] = object; //TimerStart
		if (unittype == IndexOfSleepTimer + 2 && macrorec[0] != nullptr && macrorec[2] != nullptr) //TimerBlock match TimerStart 
		{
			static_cast<TimerBlock*>(object)->setMatchedObject(static_cast<TimerStart*>(macrorec[2]));
		}
		return object;
	}

	constexpr const char* SharpCommentTokenA = "#";
	//constexpr const char* DoubleSlashTokenA = "//";
	constexpr const char* EndMacroTokenA = PressHoldMacroMapUnit::EndMacroToken;
	constexpr const char* IncludeFileTokenA = "Include";
	constexpr const char* MasterControlTokenA = AL1SKei::Token_Set;

	constexpr const char* const MasterControlList[] =
	{
	/* 0*/	AL1SKei::Token_HardwareMode,
	/* 1*/	AL1SKei::Token_SoftwareMode,
	/* 2*/	AL1SKei::Token_ZoomSize
	};
	constexpr auto MasterControlListSize = sizeof(MasterControlList) / sizeof(MasterControlList[0]);

	static inline int GetMasterControlType(const wchar_t* line, const MomoStringTools<wchar_t>::IndexInterval& ctrltype)
	{
		for (size_t i = 0; i < MasterControlListSize; i++)
		{
			if (TokenAEqualsWI(MasterControlList[i], line, ctrltype)) return (int)i;
		}
		return -1;
	}
	static inline bool ParseControlParams(const wchar_t* line, MomoStringTools<wchar_t>::IndexInterval* params, size_t nparams,
		int cttype, double* prnum)
	{
		//*See*/ MasterControlList;
		switch(cttype) //Parse params
		{
		case 0: case 1:
			if (nparams != 0) return false;
			break;
		case 2:
			if (nparams == 0) 
			{
				prnum[0] = AL1SKei::DefaultZoomWidth; 
				prnum[1] = AL1SKei::DefaultZoomHeight; 
			}
			else if(nparams != 1 || WGetDoubles(prnum, 2, line, params[0]) != 2) return false;
			break;
		default: 
			return false; 	
		}
		return true;
	}
};
using namespace KeyMapUnitFactorySpecific;

KeyMapUnit* KeyMapUnitFactory::parseLine_x(const std::wstring& line, int& retflag, KeyMapUnit** macrorec)
{
	auto len = line.size();
	for (size_t i = 0; i + 1 < len; i++) if (line[i] == (wchar_t)'/' && line[i + 1] == (wchar_t)'/') { len = i; break; }
	auto parts = MomoStringTools<wchar_t>::split_trim(line, len, TokenSeparatorSet, LineTokensLimit);
	size_t ntokens = parts.size();
	if (ntokens == 0 || (ntokens == 1 && parts[0].first == parts[0].second)) { retflag = NoFlag; return nullptr; }
	if (TokenALeadsWI(SharpCommentTokenA, line.c_str(), parts[0])) { retflag = CommentLineFlag; return nullptr; }
	//if (TokenALeadsWI(DoubleSlashTokenA, line.c_str(), parts[0])) { *retflag = CommentLineFlag; return nullptr; }
	if (TokenAEqualsWI(EndMacroTokenA, line.c_str(), parts[0])) { retflag = EndMacroFlag; return nullptr; }
	if (TokenAEqualsWI(IncludeFileTokenA, line.c_str(), parts[0])) { retflag = IncludeFileFlag; return nullptr; }
	if (TokenAEqualsWI(MasterControlTokenA, line.c_str(), parts[0])) { retflag = MasterControlFlag; return nullptr; }
	int keycode = WIQueryKeyCode(line.c_str(), parts[0]);
	if (keycode != 0) return CreateSpecificKeyMapUnit(this, keycode, line.c_str(), parts.data() + 1, --ntokens, retflag, macrorec);
	else return CreateSpecificKeyMapUnit(this, 0, line.c_str(), parts.data(), ntokens, retflag, macrorec);
}

bool KeyMapUnitFactory::parseMasterControlLine_x(const std::wstring &line)
{
	auto len = line.size();
	for(size_t i = 0; i + 1 < len; i++) if(line[i] == (wchar_t)'/' && line[i + 1] == (wchar_t)'/') { len = i; break;}
	auto parts = MomoStringTools<wchar_t>::split_trim(line, len, TokenSeparatorSet, LineTokensLimit);
	size_t ntokens = parts.size();
	if (ntokens >= 2) 
	{
		int cttype = GetMasterControlType(line.c_str(), parts[1]); 
		double prnum[ParseParametersLimit] = {0.0};
		AL1SKei* mcistc = (MasterControlObject != nullptr) ? static_cast<AL1SKei*>(MasterControlObject) : nullptr;
		if(cttype != -1 && ParseControlParams(line.c_str(), parts.data() + 2, ntokens - 2, cttype, prnum))	
		{
			switch (cttype)
			{
			case 0: if (mcistc != nullptr) mcistc->setHardwareModeOnOff(true); break;
			case 1: if (mcistc != nullptr) mcistc->setHardwareModeOnOff(false); break;
			case 2: if (mcistc != nullptr) mcistc->setCustomZoomSize(prnum[0], prnum[1]); break;
			default: return false;
			}
			return true;
		}
	}
	return false;
}

KeyMapUnitFactory::KeyMapUnitFactory()
{
	MasterControlObject = nullptr;
}

KeyMapUnitFactory::~KeyMapUnitFactory() {}

void KeyMapUnitFactory::clearAlreadyIncludedFiles()
{
	AlreadyIncludedFiles.clear();
	AntiIncludeRecursion.clear();
}

void KeyMapUnitFactory::reset()
{
	MasterControlObject = nullptr;
	this->clearAlreadyIncludedFiles();
}

std::vector<KeyMapUnit*> KeyMapUnitFactory::parseFile(const wchar_t* rpath, AL1SKei* masterobj)
{
	MasterControlObject = masterobj;
	return this->parseFile_x(std::wstring(rpath));
}

std::vector<KeyMapUnit*> KeyMapUnitFactory::parseFile(const std::wstring& rpath, AL1SKei* masterobj)
{
	MasterControlObject = masterobj;
	return this->parseFile_x(rpath);
}
