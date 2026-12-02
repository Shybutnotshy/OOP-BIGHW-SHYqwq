/* BigHW */
#include <iostream>
#include <iomanip> //用于debug信息打印时的格式
#include <fstream>
// 不再允许加入任何头文件，特别是<Windows.h>/<Wingdi.h>，查到就是0分甚至是倒扣-20 ！！！
using namespace std;

#include "12-b10-bmp.h"

/***************************************************************************
  函数名称：bitmap::bitmap
  功    能：打开指定bmp文件，读出文件头、信息头、颜色表及全部点阵颜色
  输入参数：const char *const filename：bmp文件名，可带路径
            const bool is_debug：是否输出调试信息
  返 回 值：无
  说    明：is_debug，用于查看调试信息，不需要实现（或者按自己的方式实现，对debug的输出不做要求）
           其余内容按需补充
 ***************************************************************************/
bitmap::bitmap(const char *const filename, const bool is_debug) : is_debug(is_debug)
{
    width = 0;
    height = 0;
    bit_cnt = 0;
    color_cnt = 0;
    row_bytes = 0;
    bottom_up = false;
    is_valid = false;
    grid = NULL;

    for (int i = 0; i < BMP_MAX_COLORS; i++) {
        color_mem[i][0] = 0x00;
        color_mem[i][1] = 0x00;
        color_mem[i][2] = 0x00;
    }

    if (filename == NULL) {
        return;
    }

    if (BMP_load_file(filename) == 0) {
        is_valid = true;
    }
    else {
        BMP_grid_clear();
    }
}

/***************************************************************************
  函数名称：bitmap::~bitmap
  功    能：
  输入参数：
  返 回 值：
  说    明：按需补充
 ***************************************************************************/
bitmap::~bitmap()
{
    BMP_grid_clear();
}

/***************************************************************************
  函数名称：bitmap::BMP_calc_bytes
  功    能：计算bmp每一行所占的字节数
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
int bitmap::BMP_calc_bytes() const
{
    return ((width * bit_cnt + 31) / 32) * 4;
}

/***************************************************************************
  函数名称：bitmap::BMP_grid_clear
  功    能：释放空间
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
void bitmap::BMP_grid_clear()
{
    if (grid != NULL) {
        delete[] grid;
        grid = NULL;
    }
}

/***************************************************************************
  函数名称：bitmap::BMP_load_file
  功    能：读取bmp文件数据并解码
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
int bitmap::BMP_load_file(const char *const filename)
{
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cout << "打开文件[" << filename << "]失败." << endl;
        return -1;
    }

    st_bmp_file_header file_header;
    if (!file.read(reinterpret_cast<char *>(&file_header), sizeof(file_header))) {
        return -1;
    }
    if (file_header.bf_type != 0x4D42) {
        return -1;
    }

    st_bmp_info_header info_header;
    if (!file.read(reinterpret_cast<char *>(&info_header), sizeof(info_header))) {
        return -1;
    }
    if (info_header.bi_size < BMP_INFO_HEADER_BYTES) {
        return -1;
    }
    if (info_header.bi_size > BMP_INFO_HEADER_BYTES) {
        file.seekg((long)(info_header.bi_size - BMP_INFO_HEADER_BYTES), ios::cur);
        if (!file) {
            return -1;
        }
    }
    if (info_header.bi_planes != 1) {
        return -1;
    }

    bit_cnt = (int)info_header.bi_bit_count;
    if (bit_cnt != 1 && bit_cnt != 4 && bit_cnt != 8 && bit_cnt != 24 && bit_cnt != 32) {
        return -1;
    }
    if (info_header.bi_compression != 0 && (bit_cnt < 24 || info_header.bi_compression != 3)) {
        return -1;
    }

    width = info_header.bi_width;
    height = info_header.bi_height;
    bottom_up = true;
    if (height < 0) {
        height = -height;
        bottom_up = false;
    }
    if (width <= 0 || height <= 0) {
        return -1;
    }

    if (bit_cnt <= 8) {
        color_cnt = (int)info_header.bi_clr_used;
        if (color_cnt == 0) {
            color_cnt = 1 << bit_cnt;
        }
        if (color_cnt > BMP_MAX_COLORS) {
            color_cnt = BMP_MAX_COLORS;
        }

        st_bmp_color_entry entry;
        for (int i = 0; i < color_cnt; i++) {
            if (!file.read(reinterpret_cast<char *>(&entry), sizeof(entry))) {
                return -1;
            }
            color_mem[i][0] = entry.red;
            color_mem[i][1] = entry.green;
            color_mem[i][2] = entry.blue;
        }
    }

    row_bytes = BMP_calc_bytes();

    file.seekg(0, ios::end);
    long file_size = (long)file.tellg();
    long data_bytes = file_size - (long)file_header.bf_off_bits;
    long need_bytes = (long)row_bytes * (long)height;
    if (data_bytes < need_bytes) {
        return -1;
    }

    file.seekg((long)file_header.bf_off_bits, ios::beg);
    if (!file) {
        return -1;
    }

    grid = new unsigned char[(size_t)width * (size_t)height * BMP_RGB_CHANNELS];
    if (grid == NULL) {
        return -1;
    }

    unsigned char *row_data = new unsigned char[(size_t)row_bytes];
    if (row_data == NULL) {
        return -1;
    }

    for (int i = 0; i < height; i++) {
        if (!file.read(reinterpret_cast<char *>(row_data), (long)row_bytes)) {
            delete[] row_data;
            return -1;
        }
        BMP_decode_row(row_data, bottom_up ? (height - 1 - i) : i);
    }
    delete[] row_data;

    if (is_debug) {
        BMP_print_info(filename, file_size);
    }

    return 0;
}

/***************************************************************************
  函数名称：bitmap::BMP_decode_row
  功    能：按位深度解码
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
void bitmap::BMP_decode_row(const unsigned char *const row, const int image_row)
{
    for (int x = 0; x < width; x++) {
        unsigned char red = 0x00;
        unsigned char green = 0x00;
        unsigned char blue = 0x00;

        switch (bit_cnt) {
            case 1: {
                int index = (row[x / 8] >> (7 - (x % 8))) & 0x01;
                red = color_mem[index][0];
                green = color_mem[index][1];
                blue = color_mem[index][2];
                break;
            }
            case 4: {
                int index = ((x % 2) == 0) ? ((row[x / 2] >> 4) & 0x0F) : (row[x / 2] & 0x0F);
                red = color_mem[index][0];
                green = color_mem[index][1];
                blue = color_mem[index][2];
                break;
            }
            case 8: {
                int index = row[x];
                red = color_mem[index][0];
                green = color_mem[index][1];
                blue = color_mem[index][2];
                break;
            }
            case 24: {
                blue = row[x * 3];
                green = row[x * 3 + 1];
                red = row[x * 3 + 2];
                break;
            }
            default: {
                blue = row[x * 4];
                green = row[x * 4 + 1];
                red = row[x * 4 + 2];
                break;
            }
        }

        unsigned char *dst = grid + ((size_t)image_row * (size_t)width + (size_t)x) * BMP_RGB_CHANNELS;
        dst[0] = red;
        dst[1] = green;
        dst[2] = blue;
    }
}

/***************************************************************************
  函数名称：bitmap::BMP_print_info
  功    能：Debug
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
void bitmap::BMP_print_info(const char *const filename, const long file_size) const
{
    cout << "-------------- 调试信息 --------------" << endl;
    cout << " bmp文件名   : " << filename << endl;
    cout << " 文件大小    : " << file_size << " 字节" << endl;
    cout << " 图像宽度    : " << width << endl;
    cout << " 图像高度    : " << height << endl;
    cout << " 位深度      : " << bit_cnt << endl;
    cout << " 颜色表颜色数: " << color_cnt << endl;
    cout << " 每行字节数  : " << row_bytes << endl;
    cout << " 存储方向    : " << (bottom_up ? "自下而上" : "自上而下") << endl;
    cout << " 点阵字节数  : " << (long)row_bytes * (long)height << endl;
    cout << "--------------------------------------" << endl;
}

/***************************************************************************
  函数名称：bitmap::show
  功    能：
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
int bitmap::show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror,
                 void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const
{
    if (is_valid == false || grid == NULL) {
        return -1;
    }
    if (draw_point == NULL) {
        return -1;
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int src_x = x;
            int dst_x = 0;
            int dst_y = 0;

            if (is_mirror) {
                src_x = width - 1 - x;
            }

            switch (angle) {
                case 90: {
                    dst_x = y;
                    dst_y = width - 1 - src_x;
                    break;
                }
                case 180: {
                    dst_x = width - 1 - src_x;
                    dst_y = height - 1 - y;
                    break;
                }
                case 270: {
                    dst_x = height - 1 - y;
                    dst_y = src_x;
                    break;
                }
                default: {
                    dst_x = src_x;
                    dst_y = y;
                    break;
                }
            }

            const unsigned char *src = grid + ((size_t)y * (size_t)width + (size_t)x) * BMP_RGB_CHANNELS;
            draw_point(top_left_x + dst_x, top_left_y + dst_y, src[0], src[1], src[2]);
        }
    }

    return 0;
}
