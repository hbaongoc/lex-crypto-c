# LEX Crypto Project - C Implementation

![Language](https://img.shields.io/badge/Language-C-blue)
![Standard](https://img.shields.io/badge/Standard-C99-orange)
![Status](https://img.shields.io/badge/Status-In%20Development-yellow)
![License](https://img.shields.io/badge/License-MIT-green)

## 1. Giới thiệu (Overview)

LEX Crypto Project là bài tập lớn môn Lý thuyết mật mã,
tập trung nghiên cứu và triển khai thuật toán mật mã dòng
LEX (Leak Extraction) bằng ngôn ngữ C thuần.

LEX được đề xuất bởi Alex Biryukov, xây dựng dựa trên
cấu trúc của thuật toán mã hóa khối AES.

Thay vì chỉ sử dụng kết quả cuối cùng của AES, LEX trích
xuất các byte từ trạng thái trung gian trong các vòng
biến đổi AES để tạo ra dòng khóa (keystream).

Quá trình mã hóa và giải mã được thực hiện bằng phép XOR
giữa dữ liệu và dòng khóa.

Dự án phục vụ mục đích nghiên cứu và học tập, không được
khuyến nghị sử dụng để bảo mật dữ liệu thực tế.

## 2. Mục tiêu (Objectives)

- Nghiên cứu cơ sở toán học của AES và LEX.
- Triển khai các phép toán trên trường hữu hạn GF(2^8).
- Xây dựng thuật toán AES-128 bằng C thuần.
- Triển khai cơ chế trích xuất dòng khóa của LEX.
- Xây dựng cơ chế khởi tạo khóa và IV.
- Thực hiện mã hóa và giải mã dữ liệu.
- Kiểm thử từng module và toàn bộ hệ thống.
- Quản lý mã nguồn và làm việc nhóm bằng Git/GitHub.

## 3. Yêu cầu kỹ thuật (Technical Requirements)

| Nội dung | Yêu cầu |
|---|---|
| Ngôn ngữ | C thuần |
| Tiêu chuẩn | C99 |
| Trình biên dịch | GCC |
| Khóa AES | 128 bit |
| IV | 128 bit |
| Thư viện được phép | stdio.h, math.h |
| Thư viện mật mã ngoài | Không sử dụng |
| Unit Testing | C |
| Quản lý mã nguồn | Git/GitHub |
| CI/CD | GitHub Actions |

Toàn bộ các phép toán mật mã phải được tự triển khai,
không sử dụng OpenSSL hoặc các thư viện mật mã có sẵn.

## 4. Cấu trúc dự án (Project Structure)

Cấu trúc dự kiến sau khi hoàn thành các module:

```text
lex-crypto-c/
├── .github/
│   └── workflows/
│       └── ci.yml
├── docs/
├── include/
│   ├── core/
│   │   ├── gf256.h
│   │   └── matrix_state.h
│   ├── aes/
│   │   ├── sbox.h
│   │   ├── transforms.h
│   │   ├── key_schedule.h
│   │   └── standard_aes.h
│   └── lex/
│       ├── extractor.h
│       ├── round_engine.h
│       ├── validation.h
│       ├── context.h
│       ├── iv_setup.h
│       ├── keystream.h
│       └── api.h
├── src/
│   ├── core/
│   │   ├── gf256.c
│   │   └── matrix_state.c
│   ├── aes/
│   │   ├── sbox.c
│   │   ├── transforms.c
│   │   ├── key_schedule.c
│   │   └── standard_aes.c
│   ├── lex/
│   │   ├── extractor.c
│   │   ├── round_engine.c
│   │   ├── validation.c
│   │   ├── context.c
│   │   ├── iv_setup.c
│   │   ├── keystream.c
│   │   └── api.c
│   └── main.c
├── tests/
│   ├── test_gf256.c
│   ├── test_matrix_state.c
│   ├── test_sbox.c
│   ├── test_transforms.c
│   ├── test_key_schedule.c
│   ├── test_aes.c
│   ├── test_extractor.c
│   ├── test_round_engine.c
│   ├── test_context.c
│   ├── test_iv_setup.c
│   ├── test_keystream.c
│   └── test_lex.c
├── results/
├── Makefile
├── .gitignore
├── LICENSE
└── README.md
```

## 5. Phân công công việc (Team Responsibilities)

| Thành viên | Phần việc | Branch | File mã nguồn |
|---|---|---|---|
| TV1 | GF256, Matrix State, AES Transforms | `feature/gf256-transforms` | `core/gf256.c`, `core/matrix_state.c`, `aes/sbox.c`, `aes/transforms.c` |
| TV2 | Key Schedule, AES-128 | `feature/aes-core` | `aes/key_schedule.c`, `aes/standard_aes.c` |
| TV3 | LEX Engine, Leak Extraction | `feature/lex-engine` | `lex/extractor.c`, `lex/round_engine.c` |
| TV4 | Context, Validation, IV Setup | `feature/context-setup` | `lex/validation.c`, `lex/context.c`, `lex/iv_setup.c` |
| TV5 | Keystream Buffer, API, Demo | `feature/stream-api` | `lex/keystream.c`, `lex/api.c`, `main.c` |

Các đường dẫn mã nguồn trong bảng được tính từ thư mục
`src/`.

Mỗi thành viên chịu trách nhiệm xây dựng file header,
mã nguồn, unit test và tài liệu cho module được giao.

### 5.1. Thành viên 1 - GF256 và AES Transforms

- Phép cộng trên GF(2^8).
- Phép nhân trên GF(2^8).
- Phép nhân với x (xtime).
- Chuyển đổi dữ liệu sang ma trận trạng thái AES.
- Xây dựng AES S-box.
- SubBytes.
- ShiftRows.
- MixColumns.
- AddRoundKey.
- Kiểm thử các phép biến đổi.

### 5.2. Thành viên 2 - AES Core

- AES-128 Key Expansion.
- RotWord.
- SubWord.
- Rcon.
- Sinh các round key.
- Xây dựng các vòng mã hóa AES.
- Triển khai AES-128 hoàn chỉnh.
- Kiểm thử bằng AES test vector chuẩn.

### 5.3. Thành viên 3 - LEX Engine

- Xây dựng cơ chế Leak Extraction.
- Xác định vị trí byte cần trích xuất.
- Xây dựng LEX Round Engine.
- Cập nhật trạng thái sau mỗi vòng.
- Sinh dữ liệu keystream từ trạng thái trung gian.
- Kiểm thử cơ chế trích xuất và cập nhật trạng thái.

### 5.4. Thành viên 4 - Context và IV Setup

- Kiểm tra tính hợp lệ của dữ liệu đầu vào.
- Xây dựng cấu trúc LEX Context.
- Khởi tạo khóa.
- Khởi tạo IV.
- Khởi tạo trạng thái nội bộ.
- Kiểm thử quá trình khởi tạo.

### 5.5. Thành viên 5 - Keystream và API

- Xây dựng bộ đệm keystream.
- Quản lý quá trình sinh dòng khóa.
- Xây dựng API mã hóa.
- Xây dựng API giải mã.
- Xây dựng chương trình demo.
- Kiểm thử tích hợp toàn bộ hệ thống.

## 6. Kiến trúc hệ thống (System Architecture)

```text
         Key (128 bit)       IV (128 bit)
               |                  |
               v                  |
         Key Expansion            |
               |                  |
               +--------+---------+
                        |
                        v
                  Context Setup
                        |
                        v
                  LEX Round Engine
                        |
                        v
                  Leak Extraction
                        |
                        v
                  Keystream Buffer
                        |
                        v
Input Data ----------> XOR ----------> Output Data
```

### Mã hóa

Ciphertext = Plaintext XOR Keystream

### Giải mã

Plaintext = Ciphertext XOR Keystream

Quá trình giải mã sử dụng cùng cơ chế sinh dòng khóa
với quá trình mã hóa.

## 7. Quản lý Branch (Branch Strategy)

```text
main
└── dev
    ├── feature/gf256-transforms
    ├── feature/aes-core
    ├── feature/lex-engine
    ├── feature/context-setup
    └── feature/stream-api
```

- `main`: Phiên bản ổn định của dự án.
- `dev`: Nhánh tích hợp các module.
- `feature/*`: Nhánh phát triển của từng thành viên.

Không commit trực tiếp vào main hoặc dev sau khi thiết
lập Branch Protection.

Mọi thay đổi từ feature branch phải được kiểm thử,
tạo Pull Request và được thành viên khác review trước
khi merge vào dev.

## 8. Quy trình làm việc (Git Workflow)

### Clone repository

```bash
git clone https://github.com/hbaongoc/lex-crypto-c.git
cd lex-crypto-c
```

### Chuyển sang branch được phân công

Ví dụ đối với TV1:

```bash
git fetch origin
git switch feature/gf256-transforms
```

### Cập nhật code mới nhất từ dev

```bash
git fetch origin
git merge origin/dev
```

### Commit và push

```bash
git status
git add <file>
git commit -m "feat(core): implement GF256 arithmetic"
git push origin feature/gf256-transforms
```

### Tạo Pull Request

1. Truy cập repository trên GitHub.
2. Chọn Pull requests.
3. Chọn New pull request.
4. Chọn base branch là dev.
5. Chọn compare branch là feature branch.
6. Mô tả nội dung đã thực hiện.
7. Yêu cầu thành viên khác review.
8. Merge sau khi được approve và vượt qua các kiểm tra.

## 9. Quy định Commit (Commit Convention)

| Prefix | Ý nghĩa |
|---|---|
| feat | Thêm chức năng mới |
| fix | Sửa lỗi |
| test | Thêm hoặc sửa unit test |
| docs | Cập nhật tài liệu |
| refactor | Cải thiện cấu trúc mã nguồn |
| chore | Công việc cấu hình dự án |
| ci | Cập nhật GitHub Actions |

Ví dụ:

```text
feat(core): implement GF256 arithmetic
feat(aes): implement AES transformations
feat(lex): implement leak extraction
test(aes): add AES-128 test vectors
fix(lex): correct keystream extraction
docs: update project documentation
ci: add GCC build and test workflow
```

## 10. Biên dịch và kiểm thử (Build and Testing)

### Kiểm tra trình biên dịch

```bash
gcc --version
```

### Biên dịch

Sau khi Makefile và mã nguồn được hoàn thiện:

```bash
make
```

### Chạy unit test

```bash
make test
```

### Xóa các file được tạo khi biên dịch

```bash
make clean
```

Các lệnh make yêu cầu GNU Make được cài đặt trên máy.

### Kế hoạch kiểm thử

| Module | Nội dung kiểm thử |
|---|---|
| GF256 | Phép cộng, phép nhân, xtime |
| Matrix State | Chuyển đổi byte và ma trận |
| S-box | Giá trị thay thế byte |
| AES Transforms | SubBytes, ShiftRows, MixColumns, AddRoundKey |
| Key Schedule | Kiểm tra các round key |
| AES-128 | Test vector chuẩn |
| LEX Engine | Trạng thái và byte trích xuất |
| Context | Khởi tạo khóa và IV |
| Keystream | Tính liên tục của dòng khóa |
| API | Mã hóa và giải mã |
| Integration | Kiểm thử toàn bộ thuật toán LEX |

## 11. Continuous Integration (CI)

GitHub Actions dự kiến thực hiện tự động:

- Biên dịch mã nguồn bằng GCC.
- Kiểm tra theo tiêu chuẩn C99.
- Kiểm tra cảnh báo của trình biên dịch.
- Chạy unit test.
- Chạy kiểm thử tích hợp.
- Báo cáo kết quả kiểm thử.

Pull Request phải đáp ứng các điều kiện kiểm thử và
review được thiết lập trước khi merge.





