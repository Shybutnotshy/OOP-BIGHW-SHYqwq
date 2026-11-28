/* BigHW */
#pragma once

// 不允许加入任何头文件，特别是<Windows.h>/<Wingdi.h>，查到就是0分甚至是倒扣-20 ！！！

// 关于BMP的微软官方文档：
//  https://learn.microsoft.com/zh-cn/windows/win32/api/wingdi/ns-wingdi-bitmap

// 自行查阅相关资料，了解下面这几个预编译命令的作用，看能否给你的作业带来方便！！！
// #pragma pack(show) //以警告信息的形式显示当前字节对齐的值
// #pragma pack(push) //将当前字节对齐值压入编译器栈的栈顶
// #pragma pack(push, 4) //将当前字节对齐值压入编译器栈的栈顶，然后再将4设置当前值
// #pragma pack(pop)  //将编译器栈栈顶的字节对齐值弹出并设置为当前值
// #pragma pack() //不带参数是恢复默认值

// 允许定义其它需要的结构体（类）、常量、常变量等

#define BMP_FILE_HEADER_BYTES   14
#define BMP_INFO_HEADER_BYTES   40
#define BMP_MAX_PALETTE_COLORS  256
#define BMP_RGB_CHANNELS        3
#define BMP_COLOR_ENTRY_BYTES   4

/* 按1字节对齐，才能用一次read直接把文件头/信息头读进结构体，不用逐字节拼装 */
#pragma pack(push, 1)
typedef struct st_bmp_file_header {
    unsigned short bf_type;
    unsigned int bf_size;
    unsigned short bf_reserved1;
    unsigned short bf_reserved2;
    unsigned int bf_off_bits;
} st_bmp_file_header;

typedef struct st_bmp_info_header {
    unsigned int bi_size;
    int bi_width;
    int bi_height;
    unsigned short bi_planes;
    unsigned short bi_bit_count;
    unsigned int bi_compression;
    unsigned int bi_size_image;
    int bi_x_pels_per_meter;
    int bi_y_pels_per_meter;
    unsigned int bi_clr_used;
    unsigned int bi_clr_important;
} st_bmp_info_header;

typedef struct st_bmp_color_entry {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char reserved;
} st_bmp_color_entry;
#pragma pack(pop)

class bitmap {
  private:
    const bool is_debug;
    /* 自行添加你需要的数据成员及成员函数，不限制数量 */
    int width;
    int height;
    int bit_count;
    int palette_colors;
    int row_bytes;
    bool bottom_up;
    bool is_valid;
    unsigned char palette[BMP_MAX_PALETTE_COLORS][BMP_RGB_CHANNELS];
    unsigned char *pixel_colors;

    int bmp_get_row_bytes() const;
    void bmp_release();
    int bmp_load_file(const char *const filename);
    void bmp_decode_row(const unsigned char *const row, const int image_row);
    void bmp_print_debug_info(const char *const filename, const long file_size) const;

  public:
    /* 公有部分不允许添加任何内容 */
    bitmap(const char *const filename, const bool is_debug);
    ~bitmap();
    int show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror,
             void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const;
};
