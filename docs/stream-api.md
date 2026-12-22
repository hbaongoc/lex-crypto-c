# Keystream, API và demo

## 1. Cách sử dụng

1. Khởi tạo `lex_context_t` bằng `lex_context_init`.
2. Nạp khóa 16 byte bằng `lex_context_set_key` và IV 16 byte bằng `lex_iv_setup`.
3. Gọi `lex_encrypt` hoặc `lex_decrypt` với context, dữ liệu vào, dữ liệu ra và số byte.
4. Kiểm tra kết quả mỗi lần gọi. Giá trị `LEX_OK` cho biết thao tác thành công.
5. Gọi `lex_context_clear` khi kết thúc.

Khi giải mã, dùng cùng khóa và IV của bản mã, bắt đầu từ đúng vị trí của dòng khóa. Demo trong `src/main.c` nạp lại IV trước khi giải mã. Khóa và IV bằng 0 chỉ dùng cho ví dụ học tập.

## 2. Bộ đệm

`lex_keystream_read` đọc dòng khóa. `lex_keystream_apply` dùng chung vị trí đọc và XOR từng byte với dữ liệu đầu vào nếu có. API mã hóa và giải mã đều gọi hàm này sau khi kiểm tra dữ liệu.

Mỗi khối có 40 byte. Đọc 15 byte thì còn 25 byte. Lần đọc tiếp theo cần 30 byte sẽ dùng hết 25 byte còn lại rồi lấy 5 byte từ khối mới.

Mỗi IV cho phép tối đa 500 khối, tương ứng 20 000 byte. Nếu yêu cầu vượt quá số byte còn lại, hàm trả về `LEX_ERR_IV_EXHAUSTED` trước khi ghi dữ liệu. Đổi khóa thì phải nạp lại IV.

## 3. Kiểm thử

Chạy `make test` tại thư mục gốc và `make run` để xem demo.

| Tệp | Nội dung | Số ca |
| --- | --- | --- |
| `tests/test_keystream.c` | Đọc từng phần, đối chiếu với engine, kiểm tra biên bộ đệm và giới hạn IV | 13 |
| `tests/test_lex.c` | Kiểm tra đầu vào, mã hóa và giải mã dữ liệu nhị phân, xử lý tại chỗ và chia nhỏ dữ liệu | 12 |
