# Context, Validation và IV Setup

## 1. Giới thiệu

Phần này xây dựng cấu trúc LEX Context để lưu trạng thái của bộ mã
LEX, kiểm tra dữ liệu đầu vào và thực hiện quá trình khởi tạo gồm:
khởi tạo khóa, khởi tạo IV và khởi tạo trạng thái nội bộ.

## 2. Cấu trúc chương trình

| File | Chức năng |
|---|---|
| validation.c | Kiểm tra khóa, IV và dữ liệu đầu vào |
| context.c | Cấu trúc LEX Context, khởi tạo khóa |
| iv_setup.c | Khởi tạo IV và trạng thái nội bộ |

Phần này sử dụng:

- `aes_state_t`, `state_load()` và 4 phép biến đổi AES của TV1.
- `aes_key_expansion()` của TV2 để sinh 176 byte khóa vòng.
- `lex_run_block()` của TV3 ở chế độ AES-128 chuẩn để tính S.

## 3. Kiểm tra dữ liệu đầu vào

Các hàm trả về mã lỗi kiểu `lex_status_t`:

| Mã lỗi | Ý nghĩa |
|---|---|
| LEX_OK | Thành công |
| LEX_ERR_NULL_POINTER | Con trỏ NULL |
| LEX_ERR_KEY_LENGTH | Khóa không dài 16 byte |
| LEX_ERR_IV_LENGTH | IV không dài 16 byte |
| LEX_ERR_KEY_NOT_SET | Chưa nạp khóa |
| LEX_ERR_IV_NOT_SET | Chưa nạp IV |
| LEX_ERR_IV_EXHAUSTED | Đã dùng hết 500 lần AES cho IV hiện tại |

Hàm `lex_status_string()` trả về chuỗi mô tả lỗi để in ra màn hình.

## 4. LEX Context

| Thành phần | Ý nghĩa |
|---|---|
| round_keys[176] | 11 khóa vòng K0..K10, mỗi khóa 16 byte |
| state | Trạng thái nội bộ S |
| block_count | Số lần AES đã dùng với IV hiện tại |
| keystream[40] | Bộ đệm keystream (10 vòng x 4 byte) |
| keystream_pos, keystream_len | Vị trí đọc và số byte còn trong bộ đệm |
| key_set, iv_set | Đã nạp khóa, IV hay chưa |

Khóa vòng được lưu thành mảng 176 byte, cùng định dạng với key
schedule (TV2) và round engine (TV3): khóa vòng thứ r nằm ở
`round_keys[16*r .. 16*r+15]`.

## 5. Khởi tạo khóa

Hàm `lex_context_set_key()`:

1. Kiểm tra khóa dài 16 byte.
2. Sinh 11 khóa vòng K0..K10 bằng `aes_key_expansion()` của TV2.
3. Đặt `key_set = 1` và xóa trạng thái của IV cũ.

Sau khi đổi khóa phải nạp lại IV.

## 6. Khởi tạo IV

Theo đặc tả LEX, trạng thái ban đầu S được tạo bằng cách mã hóa IV
bằng AES-128 với khóa K:

    S = AES_K(IV)

Hàm `lex_iv_setup()`:

1. Kiểm tra đã nạp khóa và IV dài 16 byte.
2. Xóa trạng thái của IV cũ.
3. Nạp IV vào ma trận State rồi gọi `lex_run_block()` của TV3 với
   `whitening = 1` (XOR K0 trước vòng 1) và `final_mix_columns = 0`
   (vòng 10 không có MixColumns), tức là đúng AES-128 chuẩn, để
   được S.
4. Đặt `iv_set = 1`, các bộ đếm về 0.

Theo phiên bản cải tiến của LEX, mỗi IV chỉ dùng cho tối đa 500 lần
AES (500 x 40 = 20 000 byte keystream). Hàm `lex_context_begin_block()`
đếm số lần AES và trả về `LEX_ERR_IV_EXHAUSTED` khi đã đủ 500 lần,
lúc đó cần nạp IV mới.

## 7. Hướng dẫn sử dụng

    #include "lex/iv_setup.h"

    lex_context_t ctx;

    lex_context_init(&ctx);
    lex_context_set_key(&ctx, key, 16);
    lex_iv_setup(&ctx, iv, 16);

Sau khi khởi tạo, round engine của TV3 nhận khóa vòng và S từ
context:

    gf256_t s[16];

    state_store(&ctx.state, s);
    lex_engine_init(&engine, ctx.round_keys, s, &ops);

Khi không dùng nữa thì xóa khóa:

    lex_context_clear(&ctx);

## 8. Kiểm thử

| File | Nội dung | Số test case |
|---|---|---|
| test_context.c | Kiểm tra đầu vào, khởi tạo context và khóa, giới hạn 500 lần AES | 23 |
| test_iv_setup.c | Khởi tạo IV, S = AES_K(IV), dữ liệu sai | 13 |

Khóa vòng và giá trị S được đối chiếu với test vector trong FIPS-197
(Appendix A.1, B và C.1).

Chạy kiểm thử:

    make test

## 9. Kết luận

Đã xây dựng cấu trúc LEX Context, kiểm tra dữ liệu đầu vào và quá
trình khởi tạo khóa, IV của LEX. Context này cung cấp khóa vòng và
trạng thái S cho phần sinh keystream (TV3) và mã hóa, giải mã (TV5).
