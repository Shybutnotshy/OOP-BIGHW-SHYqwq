/* BigHW */
#include <iostream>
/* 添加自己需要的头文件，注意限制 */
#include <sstream>
#include <cstring>
#include <cctype>
#include <ctime>
#include "../include/class_cft.h"
using namespace std;

/* 给出各种自定义函数的实现（已给出的内容不全） */

/***************************************************************************
  函数名称：CFT_upper_char
  功    能：把英文字母统一转为大写，便于组名/项名的大小写不敏感比较
  输入参数：const char ch：待转换的字符
  返 回 值：转换后的字符（非英文字母原样返回）
  说    明：
***************************************************************************/
static char CFT_upper_char(const char ch)
{
	if (ch >= 'a' && ch <= 'z')
		return (char)(ch - 'a' + 'A');
	return ch;
}

/***************************************************************************
  函数名称：CFT_is_equal_name
  功    能：比较两个组名/项名是否相同，可指定是否区分大小写（仅对英文字母有效）
  输入参数：const string& str1：第一个字符串
			 const string& str2：第二个字符串
  返 回 值：true - 相同，false - 不同
  说    明：
***************************************************************************/
static bool CFT_is_equal_name(const string& str1, const string& str2)
{
	if (str1.size() != str2.size())
		return false;
	for (size_t i = 0; i < str1.size(); ++i) {
		if (CFT_upper_char(str1[i]) != CFT_upper_char(str2[i]))
			return false;
	}
	return true;
}

/***************************************************************************
  函数名称：CFT_is_space_char
  功    能：判断一个字符是否为空格或tab
  输入参数：const char ch：待判断的字符
  返 回 值：true - 是空格或tab，false - 不是
  说    明：
***************************************************************************/
static bool CFT_is_space_char(const char ch)
{
	return (ch == ' ' || ch == '\t');
}

/***************************************************************************
  函数名称：CFT_trim
  功    能：去除字符串前后的空格和tab
  输入参数：const string& str：待处理的字符串
  返 回 值：处理后的字符串
  说    明：
***************************************************************************/
static string CFT_trim(const string& str)
{
	size_t begin = 0;
	size_t end = str.size();

	while (begin < end && CFT_is_space_char(str[begin]))
		++begin;
	while (end > begin && CFT_is_space_char(str[end - 1]))
		--end;

	return str.substr(begin, end - begin);
}

/***************************************************************************
  函数名称：CFT_cut_comment
  功    能：截断一行中;或#或//开始的注释，再去除前后空格/tab，得到有效内容
  输入参数：const string& line：从配置文件中读出的一行
  返 回 值：该行的有效内容，为空表示该行没有有效内容
  说    明：
***************************************************************************/
static string CFT_cut_comment(const string& line)
{
	size_t cut_pos = string::npos;

	size_t semicolon_pos = line.find(';');
	if (semicolon_pos != string::npos)
		cut_pos = semicolon_pos;

	size_t sharp_pos = line.find('#');
	if (sharp_pos != string::npos && (cut_pos == string::npos || sharp_pos < cut_pos))
		cut_pos = sharp_pos;

	size_t slash_pos = line.find("//");
	if (slash_pos != string::npos && (cut_pos == string::npos || slash_pos < cut_pos))
		cut_pos = slash_pos;

	if (cut_pos == string::npos)
		return CFT_trim(line);
	return CFT_trim(line.substr(0, cut_pos));
}

/***************************************************************************
  函数名称：CFT_find_break_pos
  功    能：在有效内容中查找第一个分隔符的位置
  输入参数：const string& str：有效内容
			 const enum BREAK_CTYPE ctype：分隔符的形式
  返 回 值：分隔符的下标，-1 表示没有分隔符
  说    明：
***************************************************************************/
static int CFT_find_break_pos(const string& str, const enum BREAK_CTYPE ctype)
{
	for (size_t i = 0; i < str.size(); ++i) {
		if (ctype == BREAK_CTYPE::Equal) {
			if (str[i] == '=')
				return (int)i;
		}
		else {
			if (CFT_is_space_char(str[i]))
				return (int)i;
		}
	}
	return -1;
}

/***************************************************************************
  函数名称：CFT_get_time_string
  功    能：取当前时间的字符串形式，用于错误信息的提示
  输入参数：无
  返 回 值："年-月-日 时:分:秒"形式的字符串
  说    明：
***************************************************************************/
static string CFT_get_time_string()
{
	time_t now = time(nullptr);
	struct tm time_info;
	char buf[32] = { '\0' };

	localtime_s(&time_info, &now);
	strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &time_info);

	return string(buf);
}

/***************************************************************************
  函数名称：CFT_value_int
  功    能：把项值按int型取出，并检查是否在允许的范围内
  输入参数：const string& value：项值
			 int& ivalue：取到的int值
			 const int min_value：允许的最小值
			 const int max_value：允许的最大值
  返 回 值：true - 取到合法值，false - 项值不是合法的int或在范围外
  说    明：
***************************************************************************/
static bool CFT_value_int(const string& value, int& ivalue, const int min_value, const int max_value)
{
	istringstream in(value);
	int tmp = 0;

	in >> tmp;
	if (in.fail() || tmp < min_value || tmp > max_value)
		return false;

	ivalue = tmp;
	return true;
}

/***************************************************************************
  函数名称：CFT_value_double
  功    能：把项值按double型取出，并检查是否在允许的范围内
  输入参数：const string& value：项值
			 double& dvalue：取到的double值
			 const double min_value：允许的最小值
			 const double max_value：允许的最大值
  返 回 值：true - 取到合法值，false - 项值不是合法的double或在范围外
  说    明：
***************************************************************************/
static bool CFT_value_double(const string& value, double& dvalue, const double min_value, const double max_value)
{
	istringstream in(value);
	double tmp = 0;

	in >> tmp;
	if (in.fail() || tmp < min_value || tmp > max_value)
		return false;

	dvalue = tmp;
	return true;
}

/***************************************************************************
  函数名称：CFT_value_char
  功    能：把项值按char型取出，并检查是否在合法的字符集合中
  输入参数：const string& value：项值
			 char& chvalue：取到的char值
			 const char* const choice_set：合法字符的集合，nullptr表示任意字符均合法
  返 回 值：true - 取到合法值，false - 项值为空或不在合法字符集合中
  说    明：
***************************************************************************/
static bool CFT_value_char(const string& value, char& chvalue, const char* const choice_set)
{
	istringstream in(value);
	char tmp = '\0';

	in >> tmp;
	if (in.fail())
		return false;
	if (choice_set != nullptr && strchr(choice_set, tmp) == nullptr)
		return false;

	chvalue = tmp;
	return true;
}

/***************************************************************************
  函数名称：CFT_value_string
  功    能：把项值按字符串取出，取到第一个空格/tab之前的内容
  输入参数：const string& value：项值
			 string& token：取到的字符串
  返 回 值：true - 取到内容，false - 项值为空
  说    明：
***************************************************************************/
static bool CFT_value_string(const string& value, string& token)
{
	istringstream in(value);
	string tmp;

	in >> tmp;
	if (in.fail())
		return false;

	token = tmp;
	return true;
}

/***************************************************************************
  函数名称：CFT_value_ipaddr
  功    能：把项值按点分十进制的IPv4地址取出，转为32位无符号整数
  输入参数：const string& value：项值
			 unsigned int& ipaddr：取到的IP地址（主机序）
  返 回 值：true - 取到合法的IP地址，false - 不是合法的IPv4地址
  说    明：
***************************************************************************/
static bool CFT_value_ipaddr(const string& value, unsigned int& ipaddr)
{
	istringstream in(value);
	string token;
	unsigned int part[4] = { 0, 0, 0, 0 };
	int part_num = 0;
	size_t pos = 0;

	in >> token;
	if (in.fail())
		return false;

	while (part_num < 4) {
		if (pos >= token.size() || isdigit((unsigned char)token[pos]) == 0)
			return false;

		unsigned int one_part = 0;
		while (pos < token.size() && isdigit((unsigned char)token[pos]) != 0) {
			one_part = one_part * 10 + (unsigned int)(token[pos] - '0');
			if (one_part > 255)
				return false;
			++pos;
		}
		part[part_num] = one_part;
		++part_num;

		if (part_num < 4) {
			if (pos >= token.size() || token[pos] != '.')
				return false;
			++pos;
		}
	}

	if (pos != token.size())
		return false;

	ipaddr = (part[0] << 24) | (part[1] << 16) | (part[2] << 8) | part[3];
	return true;
}

/***************************************************************************
  函数名称：config_file_tools::CFT_find_group_exact
  功    能：按完全相同的组名查找组的下标，用于读入时合并同名组
  输入参数：const string& group_name：组名（含[]）
  返 回 值：组的下标，-1 表示没有该组
  说    明：
***************************************************************************/
int config_file_tools::CFT_find_group_exact(const string& group_name) const
{
	for (size_t i = 0; i < this->group_list.size(); ++i) {
		if (this->group_list[i].group_name == group_name)
			return (int)i;
	}
	return -1;
}

/***************************************************************************
  函数名称：config_file_tools::CFT_find_group
  功    能：按组名查找组的下标，可指定组名是否区分大小写
  输入参数：const char* const group_name：组名（含[]），简单配置文件为空串
			 const bool is_case_sensitive：组名是否区分大小写
  返 回 值：组的下标，-1 表示没有该组
  说    明：
***************************************************************************/
int config_file_tools::CFT_find_group(const char* const group_name, const bool is_case_sensitive) const
{
	if (group_name == nullptr)
		return -1;

	string wanted(group_name);

	for (size_t i = 0; i < this->group_list.size(); ++i) {
		if (is_case_sensitive) {
			if (this->group_list[i].group_name == wanted)
				return (int)i;
		}
		else {
			if (CFT_is_equal_name(this->group_list[i].group_name, wanted))
				return (int)i;
		}
	}
	return -1;
}

/***************************************************************************
  函数名称：config_file_tools::CFT_find_value
  功    能：取指定组中指定项的有效项值
  输入参数：const char* const group_name：组名（含[]），简单配置文件为空串
			 const char* const item_name：项名
			 string& value：取到的有效项值
			 const bool group_is_case_sensitive：组名是否区分大小写
			 const bool item_is_case_sensitive：项名是否区分大小写
  返 回 值：1 - 找到该项，0 - 没有该项
  说    明：
***************************************************************************/
int config_file_tools::CFT_find_value(const char* const group_name, const char* const item_name, string& value,
					const bool group_is_case_sensitive, const bool item_is_case_sensitive) const
{
	if (item_name == nullptr)
		return 0;

	int group_index = this->CFT_find_group(group_name, group_is_case_sensitive);
	if (group_index < 0)
		return 0;

	string wanted(item_name);
	const vector <ST_CFGITEM>& items = this->group_list[(size_t)group_index].items;

	for (size_t i = 0; i < items.size(); ++i) {
		if (items[i].has_break == false)
			continue;
		if (item_is_case_sensitive) {
			if (items[i].item_name == wanted) {
				value = items[i].item_value;
				return 1;
			}
		}
		else {
			if (CFT_is_equal_name(items[i].item_name, wanted)) {
				value = items[i].item_value;
				return 1;
			}
		}
	}
	return 0;
}

/***************************************************************************
  函数名称：config_file_tools::CFT_append_line
  功    能：处理配置文件中的一行，把有效内容放进对应的组中
  输入参数：const string& line：从配置文件中读出的一行
			 const int current_group：当前所在的组下标，-1 表示尚未进入任何组
  返 回 值：处理本行后所在的组下标
  说    明：
***************************************************************************/
int config_file_tools::CFT_append_line(const string& line, const int current_group)
{
	string content = CFT_cut_comment(line);
	int group_index = current_group;

	if (content.empty())
		return group_index;

	if (content.size() >= 2 && content[0] == '[' && content[content.size() - 1] == ']') {
		group_index = this->CFT_find_group_exact(content);
		if (group_index < 0) {
			ST_CFGGROUP one_group;
			one_group.group_name = content;
			this->group_list.push_back(one_group);
			group_index = (int)this->group_list.size() - 1;
		}
		return group_index;
	}

	if (group_index < 0) {
		ST_CFGGROUP one_group;
		this->group_list.push_back(one_group);
		group_index = 0;
	}

	ST_CFGITEM one_item;
	int break_pos = CFT_find_break_pos(content, this->item_separate_character_type);

	one_item.item_raw = content;
	one_item.has_break = (break_pos >= 0);
	if (break_pos >= 0) {
		one_item.item_name = CFT_trim(content.substr(0, (size_t)break_pos));
		one_item.item_value = CFT_trim(content.substr((size_t)break_pos + 1));
	}
	this->group_list[(size_t)group_index].items.push_back(one_item);

	return group_index;
}

/***************************************************************************
  函数名称：config_file_tools::CFT_load_file
  功    能：打开配置文件，按行读入并建立所有的组和项
  输入参数：无
  返 回 值：无
  说    明：
***************************************************************************/
void config_file_tools::CFT_load_file()
{
	this->group_list.clear();
	this->read_succeeded = false;

	if (this->cfgname.empty())
		return;

	ifstream in(this->cfgname.c_str(), ios_base::in | ios_base::binary);
	if (!in.is_open())
		return;

	string file_text;
	char buf[4096];

	while (in) {
		in.read(buf, sizeof(buf));
		file_text.append(buf, (size_t)in.gcount());
	}
	in.close();

	int current_group = -1;
	int line_no = 0;
	size_t pos = 0;

	while (pos <= file_text.size()) {
		size_t newline_pos = file_text.find('\n', pos);
		const bool has_newline = (newline_pos != string::npos);
		size_t line_end = has_newline ? newline_pos : file_text.size();

		string line = file_text.substr(pos, line_end - pos);
		bool has_cr = false;
		if (line.empty() == false && line[line.size() - 1] == '\r') {
			line.erase(line.size() - 1);
			has_cr = true;
		}

		++line_no;
		size_t line_bytes = line.size() + 1;
		if (has_newline && has_cr)
			++line_bytes;

		if (line_bytes > (size_t)MAX_LINE) {
			cout << CFT_get_time_string() << " 非法格式的配置文件，第[" << line_no
				 << "]行超过最大长度(" << MAX_LINE << ")." << endl;
			return;
		}

		current_group = this->CFT_append_line(line, current_group);

		if (has_newline == false)
			break;
		pos = newline_pos + 1;
	}

	this->read_succeeded = (this->group_list.size() > 0);
}

/***************************************************************************
  函数名称：config_file_tools::config_file_tools
  功    能：指定配置文件名及分隔符的形式，读入配置文件中的所有组/项
  输入参数：const char* const _cfgname：配置文件名，可带绝对路径/相对路径
			 const enum BREAK_CTYPE _ctype：项名与项值之间的分隔符形式
  返 回 值：无
  说    明：
***************************************************************************/
config_file_tools::config_file_tools(const char* const _cfgname, const enum BREAK_CTYPE _ctype)
{
	this->item_separate_character_type = _ctype;
	this->read_succeeded = false;

	if (_cfgname != nullptr)
		this->cfgname = _cfgname;

	this->CFT_load_file();
}

/***************************************************************************
  函数名称：config_file_tools::config_file_tools
  功    能：配置文件名以string方式给出，其余同上
  输入参数：const string& _cfgname：配置文件名，可带绝对路径/相对路径
			 const enum BREAK_CTYPE _ctype：项名与项值之间的分隔符形式
  返 回 值：无
  说    明：
***************************************************************************/
config_file_tools::config_file_tools(const string& _cfgname, const enum BREAK_CTYPE _ctype)
{
	this->item_separate_character_type = _ctype;
	this->read_succeeded = false;
	this->cfgname = _cfgname;

	this->CFT_load_file();
}

/***************************************************************************
  函数名称：config_file_tools::~config_file_tools
  功    能：释放本类占用的资源
  输入参数：无
  返 回 值：无
  说    明：
***************************************************************************/
config_file_tools::~config_file_tools()
{
}


/***************************************************************************
  函数名称：config_file_tools::is_read_succeeded
  功    能：判断读配置文件是否成功
  输入参数：无
  返 回 值：true - 成功，已读入所有的组/项
		   false - 失败，文件某行超长/文件全部是注释语句
  说    明：
***************************************************************************/
bool config_file_tools::is_read_succeeded() const
{
	return this->read_succeeded;
}

/***************************************************************************
  函数名称：config_file_tools::get_all_group
  功    能：返回配置文件中的所有组
  输入参数：vector <string>& ret : vector 中每项为一个组名
  返 回 值：读到的组的数量（简单配置文件的组数量为1，组名为"）
  说    明：
***************************************************************************/
int config_file_tools::get_all_group(vector <string>& ret)
{
	ret.clear();

	if (this->read_succeeded == false)
		return 0;

	for (size_t i = 0; i < this->group_list.size(); ++i)
		ret.push_back(this->group_list[i].group_name);

	return (int)ret.size();
}

/***************************************************************************
  函数名称：config_file_tools::get_all_item
  功    能：查找指定组的所有项并返回项的原始内容
  输入参数：const char* const group_name：组名
		   vector <string>& ret：vector 中每项为一个项的原始内容
		   const bool is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：项的数量，0表示空
  说    明：
***************************************************************************/
int config_file_tools::get_all_item(const char* const group_name, vector <string>& ret, const bool is_case_sensitive)
{
	ret.clear();

	if (this->read_succeeded == false)
		return 0;

	int group_index = this->CFT_find_group(group_name, is_case_sensitive);
	if (group_index < 0)
		return 0;

	const vector <ST_CFGITEM>& items = this->group_list[(size_t)group_index].items;
	for (size_t i = 0; i < items.size(); ++i)
		ret.push_back(items[i].item_raw);

	return (int)ret.size();
}

/***************************************************************************
  函数名称：config_file_tools::get_all_item
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
int config_file_tools::get_all_item(const string& group_name, vector <string>& ret, const bool is_case_sensitive)
{
	return this->get_all_item(group_name.c_str(), ret, is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_raw
  功    能：取某项的原始内容（=后的所有字符，string方式）
  输入参数：const char* const group_name
		   const char* const item_name
		   string &ret
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 找到该项，0 - 没有该项（返回0时ret的值不可信）
  说    明：
***************************************************************************/
int config_file_tools::item_get_raw(const char* const group_name, const char* const item_name, string& ret, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	return this->CFT_find_value(group_name, item_name, ret, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_raw
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
int config_file_tools::item_get_raw(const string& group_name, const string& item_name, string& ret, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_raw(group_name.c_str(), item_name.c_str(), ret, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_null
  功    能：判断某项是否存在，不返回该项的值
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 该项的项名存在
		   0 - 该项的项名不存在
  说    明：
***************************************************************************/
int config_file_tools::item_get_null(const char* const group_name, const char* const item_name, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string value;

	return this->CFT_find_value(group_name, item_name, value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_null
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_null(const string& group_name, const string& item_name, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_null(group_name.c_str(), item_name.c_str(), group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_char
  功    能：取某项的内容，返回类型为char型
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   char& value                                ：读到的char的值（返回1时可信，返回0则不可信）
		   const char* const choice_set = nullptr     ：合法的char的集合（例如："YyNn"表示合法输入为Y/N且不分大小写，该参数有默认值nullptr，表示全部字符，即不检查）
		   const char def_value = DEFAULT_CHAR_VALUE  ：读不到/读到非法的情况下的默认值，该参数有默认值DEFAULT_CHAR_VALUE，分两种情况
														 当值是   DEFAULT_CHAR_VALUE 时，返回0（值不可信）
														 当值不是 DEFAULT_CHAR_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 取到正确值
			未取到值/未取到正确值，设置了缺省值（包括设为缺省值）
		   0 - 未取到（只有为未指定默认值的情况下才会返回0）
  说    明：
***************************************************************************/
int config_file_tools::item_get_char(const char* const group_name, const char* const item_name, char& value,
					const char* const choice_set, const char def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->CFT_find_value(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive)) {
		char tmp = '\0';
		if (CFT_value_char(raw, tmp, choice_set)) {
			value = tmp;
			return 1;
		}
	}

	if (def_value != DEFAULT_CHAR_VALUE) {
		value = def_value;
		return 1;
	}
	return 0;
}

/***************************************************************************
  函数名称：config_file_tools::item_get_char
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_char(const string& group_name, const string& item_name, char& value,
					const char* const choice_set, const char def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_char(group_name.c_str(), item_name.c_str(), value, choice_set, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_int
  功    能：取某项的内容，返回类型为int型
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   int& value                                 ：读到的int的值（返回1时可信，返回0则不可信）
		   const int min_value = INT_MIN              : 期望数据范围的下限，默认为INT_MIN
		   const int max_value = INT_MAX              : 期望数据范围的上限，默认为INT_MAX
		   const int def_value = DEFAULT_INT_VALUE    ：读不到/读到非法的情况下的默认值，该参数有默认值 DEFAULT_INT_VALUE，分两种情况
														 当值是   DEFAULT_INT_VALUE 时，返回0（值不可信）
														 当值不是 DEFAULT_INT_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 取到正确值或设置了缺省值，0 - 既没取到正确值也没指定缺省值
  说    明：
***************************************************************************/
int config_file_tools::item_get_int(const char* const group_name, const char* const item_name, int& value,
					const int min_value, const int max_value, const int def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->CFT_find_value(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive)) {
		int tmp = 0;
		if (CFT_value_int(raw, tmp, min_value, max_value)) {
			value = tmp;
			return 1;
		}
	}

	if (def_value != DEFAULT_INT_VALUE) {
		value = def_value;
		return 1;
	}
	return 0;
}

/***************************************************************************
  函数名称：config_file_tools::item_get_int
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_int(const string& group_name, const string& item_name, int& value,
					const int min_value, const int max_value, const int def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_int(group_name.c_str(), item_name.c_str(), value, min_value, max_value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_double
  功    能：取某项的内容，返回类型为double型
  输入参数：const char* const group_name                  ：组名
		   const char* const item_name                   ：项名
		   double& value                                 ：读到的int的值（返回1时可信，返回0则不可信）
		   const double min_value = __DBL_MIN__          : 期望数据范围的下限，默认为INT_MIN
		   const double max_value = __DBL_MAX__          : 期望数据范围的上限，默认为INT_MAX
		   const double def_value = DEFAULT_DOUBLE_VALUE ：读不到/读到非法的情况下的默认值，该参数有默认值DEFAULT_DOUBLE_VALUE，分两种情况
															当值是   DEFAULT_DOUBLE_VALUE 时，返回0（值不可信）
															当值不是 DEFAULT_DOUBLE_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false     : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false      : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 取到正确值或设置了缺省值，0 - 既没取到正确值也没指定缺省值
  说    明：
***************************************************************************/
int config_file_tools::item_get_double(const char* const group_name, const char* const item_name, double& value,
					const double min_value, const double max_value, const double def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->CFT_find_value(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive)) {
		double tmp = 0;
		if (CFT_value_double(raw, tmp, min_value, max_value)) {
			value = tmp;
			return 1;
		}
	}

	if (def_value != DEFAULT_DOUBLE_VALUE) {
		value = def_value;
		return 1;
	}
	return 0;
}

/***************************************************************************
  函数名称：config_file_tools::item_get_double
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_double(const string& group_name, const string& item_name, double& value,
					const double min_value, const double max_value, const double def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_double(group_name.c_str(), item_name.c_str(), value, min_value, max_value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_cstring
  功    能：取某项的内容，返回类型为char * / char []型
  输入参数：const char* const group_name                  ：组名
		   const char* const item_name                   ：项名
		   char *const value                             ：读到的C方式的字符串（返回1时可信，返回0则不可信）
		   const int str_maxlen                          ：指定要读的最大长度（含尾零）
															如果<1则返回空串(不是DEFAULT_CSTRING_VALUE，虽然现在两者相同，但要考虑default值可能会改)
															如果>MAX_STRLEN 则上限为MAX_STRLEN
		   const char* const def_str                     ：读不到情况下的默认值，该参数有默认值DEFAULT_CSTRING_VALUE，分两种情况
															当值是   DEFAULT_CSTRING_VALUE 时，返回0（值不可信）
															当值不是 DEFAULT_CSTRING_VALUE 时，令value=def_value并返回1（注意，不是直接=）
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 取到正确值或设置了缺省值，0 - 既没取到正确值也没指定缺省值
  说    明：1、为简化，未对\"等做转义处理，均按普通字符
		   2、含尾零的最大长度为str_maxlen，调用时要保证有足够空间
		   3、如果 str_maxlen 超过了系统预设的上限 MAX_STRLEN，则按 MAX_STRLEN 取
***************************************************************************/
int config_file_tools::item_get_cstring(const char* const group_name, const char* const item_name, char* const value,
					const int str_maxlen, const char* const def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	int max_len = (str_maxlen > MAX_STRLEN) ? MAX_STRLEN : str_maxlen;

	if (value == nullptr)
		return 0;
	if (max_len < 1) {
		value[0] = '\0';
		return 0;
	}

	string raw;
	if (this->CFT_find_value(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive)) {
		string token;
		if (CFT_value_string(raw, token)) {
			size_t copy_len = token.size();
			if (copy_len > (size_t)(max_len - 1))
				copy_len = (size_t)(max_len - 1);
			memcpy(value, token.c_str(), copy_len);
			value[copy_len] = '\0';
			return 1;
		}
	}

	if (def_value != nullptr && strcmp(def_value, DEFAULT_CSTRING_VALUE) != 0) {
		size_t copy_len = strlen(def_value);
		if (copy_len > (size_t)(max_len - 1))
			copy_len = (size_t)(max_len - 1);
		memcpy(value, def_value, copy_len);
		value[copy_len] = '\0';
		return 1;
	}
	return 0;
}

/***************************************************************************
  函数名称：config_file_tools::item_get_cstring
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_cstring(const string& group_name, const string& item_name, char* const value,
					const int str_maxlen, const char* const def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return item_get_cstring(group_name.c_str(), item_name.c_str(), value, str_maxlen, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_string
  功    能：取某项的内容，返回类型为 string 型
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   string &value                              ：读到的string方式的字符串（返回1时可信，返回0则不可信）
		   const string &def_value                    ：读不到情况下的默认值，该参数有默认值DEFAULT_STRING_VALUE，分两种情况
															当值是   DEFAULT_STRING_VALUE 时，返回0（值不可信）
															当值不是 DEFAULT_STRING_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 取到正确值或设置了缺省值，0 - 既没取到正确值也没指定缺省值
  说    明：为简化，未对\"等做转义处理，均按普通字符
***************************************************************************/
int config_file_tools::item_get_string(const char* const group_name, const char* const item_name, string& value,
					const string& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->CFT_find_value(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive)) {
		string token;
		if (CFT_value_string(raw, token)) {
			value = token;
			return 1;
		}
	}

	if (def_value != DEFAULT_STRING_VALUE) {
		value = def_value;
		return 1;
	}
	return 0;
}

/***************************************************************************
  函数名称：config_file_tools::item_get_string
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_string(const string& group_name, const string& item_name, string& value,
					const string& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_string(group_name.c_str(), item_name.c_str(), value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：config_file_tools::item_get_ipaddr
  功    能：取某项的内容，返回类型为 IPv4 地址的32bit整型（主机序）
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   unsigned int &value                        ：读到的IP地址，32位整型方式（返回1时可信，返回0则不可信）
		   const unsigned int &def_value              ：读不到情况下的默认值，该参数有默认值DEFAULT_IPADDR_VALUE，分两种情况
															当值是   DEFAULT_IPADDR_VALUE 时，返回0（值不可信）
															当值不是 DEFAULT_IPADDR_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 取到正确值或设置了缺省值，0 - 既没取到正确值也没指定缺省值
  说    明：
***************************************************************************/
int config_file_tools::item_get_ipaddr(const char* const group_name, const char* const item_name, unsigned int& value,
					const unsigned int& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->CFT_find_value(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive)) {
		unsigned int tmp = 0;
		if (CFT_value_ipaddr(raw, tmp)) {
			value = tmp;
			return 1;
		}
	}

	if (def_value != DEFAULT_IPADDR_VALUE) {
		value = def_value;
		return 1;
	}
	return 0;
}

/***************************************************************************
  函数名称：config_file_tools::item_get_ipaddr
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_ipaddr(const string& group_name, const string& item_name, unsigned int& value,
					const unsigned int& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_ipaddr(group_name.c_str(), item_name.c_str(), value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}
