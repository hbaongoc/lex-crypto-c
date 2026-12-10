
# GF256 và AES Transforms

## 1. Giới thiệu

Phần này thực hiện các phép toán trên trường GF(2^8) và các phép biến đổi cơ bản của AES, phục vụ cho việc triển khai thuật toán LEX.

Toàn bộ chương trình được viết bằng C, không sử dụng thư viện mật mã có sẵn.

## 2. Cấu trúc chương trình

| File | Chức năng |
|---|---|
| gf256.c | Các phép toán trên GF(2^8) |
| matrix_state.c | Khởi tạo và xử lý ma trận State |
| sbox.c | Tính S-box và S-box ngược |
| transforms.c | Các phép biến đổi trong AES |

## 3. GF256

Sử dụng đa thức bất khả quy của AES:

    P(x) = x^8 + x^4 + x^3 + x + 1

Giá trị biểu diễn: 0x11B.

Các hàm đã triển khai:

| Hàm | Chức năng |
|---|---|
| gf256_add | Phép cộng |
| gf256_sub | Phép trừ |
| gf256_xtime | Nhân với 2 |
| gf256_mul | Phép nhân |
| gf256_pow | Tính lũy thừa |
| gf256_inv | Tính nghịch đảo |

Phép cộng và phép trừ được thực hiện bằng XOR.
Phần tử nghịch đảo được tính theo công thức a^254 với a khác 0.

## 4. Matrix State

State được biểu diễn dưới dạng ma trận 4x4 byte.

Dữ liệu đầu vào gồm 16 byte, được đưa vào State theo thứ tự cột:

    00 04 08 12
    01 05 09 13
    02 06 10 14
    03 07 11 15

Các hàm hỗ trợ:

| Hàm | Chức năng |
|---|---|
| state_load | Đưa dữ liệu vào State |
| state_store | Chuyển State thành mảng 16 byte |
| state_copy | Sao chép State |
| state_clear | Đưa State về 0 |
| state_print | In State ra màn hình |

## 5. S-box

S-box được tính trực tiếp bằng phép nghịch đảo trên GF(2^8)
và phép biến đổi affine.

Không sử dụng bảng tra cứu có sẵn trong phần triển khai.

| Hàm | Chức năng |
|---|---|
| aes_sbox | Tính giá trị S-box |
| aes_inv_sbox | Tính giá trị S-box ngược |
| aes_sbox_generate | Tạo bảng S-box |
| aes_inv_sbox_generate | Tạo bảng S-box ngược |

## 6. AES Transforms

| Hàm | Chức năng |
|---|---|
| aes_sub_bytes | Thay thế từng byte |
| aes_shift_rows | Dịch vòng trái các hàng |
| aes_mix_columns | Trộn dữ liệu theo cột |
| aes_add_round_key | XOR State với khóa vòng |
| aes_inv_sub_bytes | Thay thế byte ngược |
| aes_inv_shift_rows | Dịch vòng phải các hàng |
| aes_inv_mix_columns | Trộn cột ngược |

Thứ tự thực hiện một vòng AES thông thường:

    SubBytes
        |
    ShiftRows
        |
    MixColumns
        |
    AddRoundKey

Vòng cuối của AES chuẩn không thực hiện MixColumns.

## 7. Hướng dẫn sử dụng

Khai báo thư viện:

    #include "aes/transforms.h"

Ví dụ thực hiện một vòng AES:

    aes_state_t state, key;

    state_load(&state, input);
    state_load(&key, round_key);

    aes_sub_bytes(&state);
    aes_shift_rows(&state);
    aes_mix_columns(&state);
    aes_add_round_key(&state, &key);

    state_store(&state, output);

Trong đó input, round_key và output là các mảng 16 byte.

Các hàm biến đổi thực hiện trực tiếp trên State.
Khóa vòng cũng được biểu diễn bằng kiểu aes_state_t.

## 8. Kiểm thử

| Module | File kiểm thử | Số test case |
|---|---|---:|
| GF256 | test_gf256.c | 12 |
| Matrix State | test_matrix_state.c | 6 |
| S-box | test_sbox.c | 11 |
| AES Transforms | test_transforms.c | 10 |
| Tổng | | 39 |

Kiểm thử trên Linux:

    make test

Kiểm thử trên Windows:

    mingw32-make test

Các module được kiểm tra tự động bằng GitHub Actions
thông qua workflow C Build and Test.

## 9. Kết luận

Đã triển khai các phép toán GF256, xử lý State, S-box
và các phép biến đổi AES bằng ngôn ngữ C.

Các module này được sử dụng làm cơ sở cho phần mở rộng
khóa, mã hóa AES và triển khai thuật toán LEX.
