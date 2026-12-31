#pragma once

#include <string>
#include <vector>

class AL1SKei;
class KeyMapUnit;
class KeyMapUnitFactory
{
private:
	std::vector<KeyMapUnit*> parseFile_x(const std::wstring& rpath, KeyMapUnit** macrorec);
	std::vector<KeyMapUnit*> parseFile_x(const std::wstring& rpath);
protected:
	virtual	std::vector<KeyMapUnit*> parseFile_fixed(const std::wstring& rpath, KeyMapUnit** macrorec);
	virtual std::vector<KeyMapUnit*> parseIncludeLine_x(const std::wstring& oldrpath, const std::wstring& line, KeyMapUnit** macrorec);
	virtual KeyMapUnit* parseLine_x(const std::wstring& line, int &retflag, KeyMapUnit** macrorec);
	virtual bool parseMasterControlLine_x(const std::wstring& line);
	static inline int non_negative(int input) { return (input >= 0) ? input : 0;};  
protected:
	AL1SKei* MasterControlObject;
	std::vector<std::wstring> AlreadyIncludedFiles, AntiIncludeRecursion;
public:
	KeyMapUnitFactory();
	virtual ~KeyMapUnitFactory();
	virtual void clearAlreadyIncludedFiles();
	virtual void reset();
	std::vector<KeyMapUnit*> parseFile(const wchar_t* rpath, AL1SKei* masterobj);
	std::vector<KeyMapUnit*> parseFile(const std::wstring& rpath, AL1SKei* masterobj);
};