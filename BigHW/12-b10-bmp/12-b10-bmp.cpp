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
    bit_count = 0;
    palette_colors = 0;
    row_bytes = 0;
    bottom_up = false;
    is_valid = false;
    pixel_colors = NULL;

    for (int i = 0; i < BMP_MAX_PALETTE_COLORS; i++) {
        palette[i][0] = 0x00;
        palette[i][1] = 0x00;
        palette[i][2] = 0x00;
    }

    if (filename == NULL) {
        cout << "bmp文件名为空." << endl;
        return;
    }

    if (bmp_load_file(filename) == 0) {
        is_valid = true;
    }
    else {
        bmp_release();
    }
}

/***************************************************************************
  函数名称：bitmap::~bitmap
  功    能：释放点阵颜色所占的堆空间
  输入参数：无
  返 回 值：无
  说    明：按需补充
 ***************************************************************************/
bitmap::~bitmap()
{
    bmp_release();
}

/***************************************************************************
  函数名称：bitmap::bmp_get_row_bytes
  功    能：按位深度和宽度算出bmp每一行所占的字节数
  输入参数：无
  返 回 值：每行字节数（已按4字节对齐）
  说    明：bmp的行宽必须补足到4的整数倍
 ***************************************************************************/
int bitmap::bmp_get_row_bytes() const
{
    return ((width * bit_count + 31) / 32) * 4;
}

/***************************************************************************
  函数名称：bitmap::bmp_release
  功    能：释放点阵颜色所占的堆空间并清空指针
  输入参数：无
  返 回 值：无
  说    明：可重入
 ***************************************************************************/
void bitmap::bmp_release()
{
    if (pixel_colors != NULL) {
        delete[] pixel_colors;
        pixel_colors = NULL;
    }
}

/***************************************************************************
  函数名称：bitmap::bmp_load_file
  功    能：读取bmp文件头、信息头、颜色表及点阵数据，并解码成RGB三色
  输入参数：const char *const filename：bmp文件名，可带路径
  返 回 值：0：成功，-1：失败
  说    明：失败时已在屏幕上给出提示
 ***************************************************************************/
int bitmap::bmp_load_file(const char *const filename)
{
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cout << "打开文件[" << filename << "]失败." << endl;
        return -1;
    }

    st_bmp_file_header file_header;
    if (!file.read(reinterpret_cast<char *>(&file_header), sizeof(file_header))) {
        cout << "文件头读取错误." << endl;
        return -1;
    }
    if (file_header.bf_type != 0x4D42) {
        cout << "文件头读取错误." << endl;
        return -1;
    }

    st_bmp_info_header info_header;
    if (!file.read(reinterpret_cast<char *>(&info_header), sizeof(info_header))) {
        cout << "位图信息头读取错误." << endl;
        return -1;
    }
    if (info_header.bi_size < BMP_INFO_HEADER_BYTES) {
        cout << "位图信息头大小[" << info_header.bi_size << "]错误." << endl;
        return -1;
    }
    if (info_header.bi_size > BMP_INFO_HEADER_BYTES) {
        file.seekg((long)(info_header.bi_size - BMP_INFO_HEADER_BYTES), ios::cur);
        if (!file) {
            cout << "位图信息头读取错误." << endl;
            return -1;
        }
    }
    if (info_header.bi_planes != 1) {
        cout << "位图平面数[" << info_header.bi_planes << "]错误." << endl;
        return -1;
    }

    bit_count = (int)info_header.bi_bit_count;
    if (bit_count != 1 && bit_count != 4 && bit_count != 8 && bit_count != 24 && bit_count != 32) {
        cout << "位图信息BitCount[" << bit_count << "]错误." << endl;
        return -1;
    }
    if (info_header.bi_compression != 0 && (bit_count < 24 || info_header.bi_compression != 3)) {
        cout << "位图压缩方式[" << info_header.bi_compression << "]错误." << endl;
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
        cout << "位图尺寸[" << info_header.bi_width << "*" << info_header.bi_height << "]错误." << endl;
        return -1;
    }

    if (bit_count <= 8) {
        palette_colors = (int)info_header.bi_clr_used;
        if (palette_colors == 0) {
            palette_colors = 1 << bit_count;
        }
        if (palette_colors > BMP_MAX_PALETTE_COLORS) {
            palette_colors = BMP_MAX_PALETTE_COLORS;
        }

        st_bmp_color_entry entry;
        for (int i = 0; i < palette_colors; i++) {
            if (!file.read(reinterpret_cast<char *>(&entry), sizeof(entry))) {
                cout << "颜色表读取错误." << endl;
                return -1;
            }
            palette[i][0] = entry.red;
            palette[i][1] = entry.green;
            palette[i][2] = entry.blue;
        }
    }

    row_bytes = bmp_get_row_bytes();

    file.seekg(0, ios::end);
    long file_size = (long)file.tellg();
    long data_bytes = file_size - (long)file_header.bf_off_bits;
    long need_bytes = (long)row_bytes * (long)height;
    if (data_bytes < need_bytes) {
        cout << "位图像素所占字节数[" << data_bytes << "]小于行列计算结果["
             << row_bytes << "*" << height << "=" << need_bytes << "]." << endl;
        return -1;
    }

    file.seekg((long)file_header.bf_off_bits, ios::beg);
    if (!file) {
        cout << "位图像素数据定位错误." << endl;
        return -1;
    }

    pixel_colors = new unsigned char[(size_t)width * (size_t)height * BMP_RGB_CHANNELS];
    if (pixel_colors == NULL) {
        cout << "位图点阵颜色空间分配失败." << endl;
        return -1;
    }

    unsigned char *row_data = new unsigned char[(size_t)row_bytes];
    if (row_data == NULL) {
        cout << "位图行数据空间分配失败." << endl;
        return -1;
    }

    for (int i = 0; i < height; i++) {
        if (!file.read(reinterpret_cast<char *>(row_data), (long)row_bytes)) {
            cout << "位图像素数据读取错误." << endl;
            delete[] row_data;
            return -1;
        }
        bmp_decode_row(row_data, bottom_up ? (height - 1 - i) : i);
    }
    delete[] row_data;

    if (is_debug) {
        bmp_print_debug_info(filename, file_size);
    }

    return 0;
}

/***************************************************************************
  函数名称：bitmap::bmp_decode_row
  功    能：把bmp中的一行点阵数据按位深度解码成RGB三色，存入点阵颜色缓冲区
  输入参数：const unsigned char *const row：一行原始数据
            const int image_row：该行在图像中的行号（自下而上存储时已换算）
  返 回 值：无
  说    明：
 ***************************************************************************/
void bitmap::bmp_decode_row(const unsigned char *const row, const int image_row)
{
    for (int x = 0; x < width; x++) {
        unsigned char red = 0x00;
        unsigned char green = 0x00;
        unsigned char blue = 0x00;

        switch (bit_count) {
        case 1: {
            int index = (row[x / 8] >> (7 - (x % 8))) & 0x01;
            red = palette[index][0];
            green = palette[index][1];
            blue = palette[index][2];
            break;
        }
        case 4: {
            int index = ((x % 2) == 0) ? ((row[x / 2] >> 4) & 0x0F) : (row[x / 2] & 0x0F);
            red = palette[index][0];
            green = palette[index][1];
            blue = palette[index][2];
            break;
        }
        case 8: {
            int index = row[x];
            red = palette[index][0];
            green = palette[index][1];
            blue = palette[index][2];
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

        unsigned char *dst = pixel_colors + ((size_t)image_row * (size_t)width + (size_t)x) * BMP_RGB_CHANNELS;
        dst[0] = red;
        dst[1] = green;
        dst[2] = blue;
    }
}

/***************************************************************************
  函数名称：bitmap::bmp_print_debug_info
  功    能：输出bmp文件的格式信息，便于检查读取得对不对
  输入参数：const char *const filename：bmp文件名
            const long file_size：文件字节数
  返 回 值：无
  说    明：仅当命令行带--debug时才会被调用
 ***************************************************************************/
void bitmap::bmp_print_debug_info(const char *const filename, const long file_size) const
{
    cout << "-------------- 调试信息 --------------" << endl;
    cout << " bmp文件名   : " << filename << endl;
    cout << " 文件大小    : " << file_size << " 字节" << endl;
    cout << " 图像宽度    : " << width << endl;
    cout << " 图像高度    : " << height << endl;
    cout << " 位深度      : " << bit_count << endl;
    cout << " 颜色表颜色数: " << palette_colors << endl;
    cout << " 每行字节数  : " << row_bytes << endl;
    cout << " 存储方向    : " << (bottom_up ? "自下而上" : "自上而下") << endl;
    cout << " 点阵字节数  : " << (long)row_bytes * (long)height << endl;
    cout << "--------------------------------------" << endl;
}

/***************************************************************************
  函数名称：bitmap::show
  功    能：按指定起点、旋转角度、镜像方式，用回调函数把每个点画到屏幕上
  输入参数：const int top_left_x：显示后图片左上角的x坐标
            const int top_left_y：显示后图片左上角的y坐标
            const int angle：逆时针旋转角度，取值0/90/180/270
            const bool is_mirror：是否以0度旋转为基准左右互换
            void (*draw_point)(...)：画点回调，由调用者提供
  返 回 值：0：成功，-1：失败
  说    明：
 ***************************************************************************/
int bitmap::show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror,
                 void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const
{
    if (is_valid == false || pixel_colors == NULL) {
        cout << "位图未正确读取，无法显示." << endl;
        return -1;
    }
    if (draw_point == NULL) {
        cout << "画点函数为空，无法显示." << endl;
        return -1;
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int source_x = x;
            int dest_x = 0;
            int dest_y = 0;

            if (is_mirror) {
                source_x = width - 1 - x;
            }

            switch (angle) {
            case 90:
                dest_x = y;
                dest_y = width - 1 - source_x;
                break;
            case 180:
                dest_x = width - 1 - source_x;
                dest_y = height - 1 - y;
                break;
            case 270:
                dest_x = height - 1 - y;
                dest_y = source_x;
                break;
            default:
                dest_x = source_x;
                dest_y = y;
                break;
            }

            const unsigned char *src = pixel_colors + ((size_t)y * (size_t)width + (size_t)x) * BMP_RGB_CHANNELS;
            draw_point(top_left_x + dest_x, top_left_y + dest_y, src[0], src[1], src[2]);
        }
    }

    return 0;
}
