# 📦 Đồ án 0/1 Knapsack Problem - Giải bằng Dynamic Programming (C++)

## 📋 Tổng quan

Dự án này giải quyết bài toán **0/1 Knapsack** sử dụng thuật toán **Dynamic Programming (DP)** với cấu trúc dữ liệu mảng động (không dùng `std::vector`). 

Bài toán được áp dụng trong bối cảnh **tối ưu hóa ngân sách quảng cáo**: với một ngân sách cố định, chọn các chiến dịch quảng cáo để tối đa hóa lợi nhuận.

## 🏗️ Cấu trúc Project

```
PTTKGT/
├── source/                    # Thư mục chứa source code
│   ├── main.cpp              # File chính, xử lý arguments và gọi hàm giải
│   ├── types.hpp             # Định nghĩa cấu trúc dữ liệu và biến global
│   ├── io.cpp                # Hàm đọc file input
│   ├── dp_knapsack.hpp       # Header file cho thuật toán DP
│   ├── dp_knapsack.cpp       # Implementation thuật toán DP 2D
│   ├── run_tests.sh          # Script bash để chạy test tự động
│   └── knapsack.exe          # File executable (sau khi compile)
│
├── data/                      # Thư mục chứa các file test
│   ├── instance_small.txt     # Test case nhỏ (5 items)
│   ├── instance_medium.txt    # Test case trung bình (10 items)
│   ├── instance_large.txt     # Test case lớn
│   ├── instance_xlarge.txt    # Test case rất lớn
│   └── marketing_datasets/    # Dataset thực tế cho marketing
│       ├── ecommerce.txt
│       ├── facebook_ads.txt
│       ├── local_business.txt
│       ├── multi_platform.txt
│       └── startup.txt
│
├── experiments/               # Thư mục chứa các test case đặc biệt
│   ├── test_huge_budget.txt
│   ├── test_many_items.txt
│   └── test_unbalanced.txt
│
├── train.csv                  # File CSV training data (dữ liệu CTR quảng cáo)
├── test.csv                   # File CSV test data (dữ liệu CTR quảng cáo)
├── convert_csv_to_knapsack.py # Script Python chuyển đổi CSV sang format knapsack
└── README.md                  # File này
```

## 🔍 Chi tiết Code

### 1. **types.hpp** - Định nghĩa cấu trúc dữ liệu

```cpp
const int MAXM = 500;  // Số lượng items tối đa

struct Ad {
    int id;            // ID của chiến dịch quảng cáo
    long long profit;  // Lợi nhuận (profit)
    long long cost;    // Chi phí (cost)
};

// Biến global (được định nghĩa trong io.cpp)
extern int M;            // Số lượng items thực tế
extern long long Budget;  // Ngân sách tối đa
extern Ad ads[MAXM];     // Mảng chứa các items
```

### 2. **io.cpp** - Đọc dữ liệu từ file

- Hàm `readInput(const char *filename)`: Đọc file input và parse dữ liệu
- Hỗ trợ format: `id profit cost` hoặc `Budget <số>`
- Tự động bỏ qua dòng trống và khoảng trắng thừa
- Xử lý lỗi: file không tồn tại, format sai, vượt quá MAXM

### 3. **dp_knapsack.cpp** - Thuật toán Dynamic Programming

**Thuật toán:**
- Sử dụng DP 2D với bảng `dp[i][w]` = lợi nhuận tối đa khi xét i items đầu tiên với ngân sách w
- Công thức: 
  ```
  dp[i][w] = max(dp[i-1][w], dp[i-1][w-cost[i]] + profit[i])
  ```
- Traceback để tìm các items được chọn

**Tối ưu hóa:**
- Kiểm tra bộ nhớ trước khi cấp phát (giới hạn 800MB)
- Xử lý overflow khi tính toán bộ nhớ
- Sử dụng `long long` để tránh tràn số
- Đo thời gian chạy bằng `chrono::high_resolution_clock`

**Output:**
- In kết quả dạng bảng đẹp với:
  - Danh sách items được chọn (ID, Profit, Cost)
  - Tổng lợi nhuận
  - Tổng chi phí / Budget
  - Thời gian chạy (ms)

### 4. **main.cpp** - Entry point

- Xử lý command-line arguments
- Gọi `readInput()` để đọc dữ liệu
- Gọi `solveDP()` để giải bài toán
- Hiển thị hướng dẫn sử dụng nếu thiếu arguments

## 📥 Định dạng Input

File input có định dạng:

```
id1 profit1 cost1
id2 profit2 cost2
id3 profit3 cost3
...
Budget <số_ngân_sách>
```

**Ví dụ:**

```
1 50 10
2 60 20
3 140 30
4 60 10
5 70 20
Budget 50
```

**Lưu ý:**
- Mỗi dòng item có 3 số: `id`, `profit`, `cost`
- Dòng Budget có thể viết hoa/thường: `Budget`, `BUDGET`, `budget`
- Dòng trống và khoảng trắng thừa sẽ được bỏ qua
- ID có thể là số nguyên bất kỳ
- Profit và Cost phải là số nguyên dương

## 🔨 Cách Biên dịch (Compile)

### Trên Windows (MinGW/MSVC):

```bash
cd PTTKGT/source
g++ -std=c++17 -O2 main.cpp io.cpp dp_knapsack.cpp -o knapsack.exe
```

### Trên Linux/macOS:

```bash
cd PTTKGT/source
g++ -std=c++17 -O2 main.cpp io.cpp dp_knapsack.cpp -o knapsack
chmod +x knapsack
```

**Giải thích flags:**
- `-std=c++17`: Sử dụng chuẩn C++17
- `-O2`: Tối ưu hóa code để chạy nhanh hơn
- `-o knapsack`: Tên file executable

## 🚀 Cách chạy chương trình

### 1. Chạy với file test cơ bản:

**Windows:**
```bash
cd PTTKGT/source
knapsack.exe ../data/instance_small.txt dp
```

**Linux/macOS:**
```bash
cd PTTKGT/source
./knapsack ../data/instance_small.txt dp
```

### 2. Chạy với các file test khác:

```bash
# Test case nhỏ
./knapsack ../data/instance_small.txt dp

# Test case trung bình
./knapsack ../data/instance_medium.txt dp

# Test case lớn
./knapsack ../data/instance_large.txt dp

# Test case rất lớn
./knapsack ../data/instance_xlarge.txt dp
```

### 3. Chạy với dataset marketing:

```bash
./knapsack ../data/marketing_datasets/ecommerce.txt dp
./knapsack ../data/marketing_datasets/facebook_ads.txt dp
./knapsack ../data/marketing_datasets/local_business.txt dp
./knapsack ../data/marketing_datasets/multi_platform.txt dp
./knapsack ../data/marketing_datasets/startup.txt dp
```

### 4. Chạy với test case đặc biệt:

```bash
./knapsack ../experiments/test_huge_budget.txt dp
./knapsack ../experiments/test_many_items.txt dp
./knapsack ../experiments/test_unbalanced.txt dp
```

### 5. Sử dụng file CSV (train.csv/test.csv):

File `train.csv` và `test.csv` là dữ liệu thực tế về click-through rate (CTR) cho quảng cáo. Để sử dụng các file này, bạn cần chuyển đổi sang định dạng input của knapsack bằng script `convert_csv_to_knapsack.py`.

**Cài đặt và sử dụng:**

```bash
# Chuyển đổi với mặc định (click làm profit, C14 làm cost)
python convert_csv_to_knapsack.py train.csv train_knapsack.txt --budget 5000

# Dùng C15 làm cost, click*200 làm profit
python convert_csv_to_knapsack.py train.csv output.txt --cost-col C15 --profit-multiplier 200 --budget 10000

# Chỉ lấy 100 dòng đầu để test nhanh
python convert_csv_to_knapsack.py train.csv test_small.txt --sample 100 --budget 1000

# Chuyển đổi test.csv
python convert_csv_to_knapsack.py test.csv test_knapsack.txt --budget 5000
```

**Các tùy chọn:**
- `--profit-col COLUMN`: Cột dùng làm profit (mặc định: 'click')
- `--cost-col COLUMN`: Cột dùng làm cost (mặc định: 'C14')
- `--budget BUDGET`: Ngân sách tối đa (mặc định: 1000)
- `--max-items N`: Số lượng items tối đa (mặc định: 500)
- `--profit-multiplier N`: Hệ số nhân cho profit khi dùng cột 'click' (mặc định: 100)
- `--sample N`: Chỉ lấy N dòng đầu tiên (để test nhanh)

**Sau khi chuyển đổi, chạy knapsack:**

```bash
cd source
./knapsack ../train_knapsack.txt dp
```

**Lưu ý về dữ liệu CSV:**
- File CSV có nhiều cột: `id`, `click`, `hour`, `C1`, `C14-C21`, etc.
- Cột `click` thường là 0 hoặc 1 (có click hay không)
- Các cột `C14-C21` có thể dùng làm cost
- Vì `click` chỉ là 0/1, nên dùng `--profit-multiplier` để tăng giá trị profit
- File CSV rất lớn (>200MB), nên dùng `--sample` để test trước

### 6. Chạy test tự động (Linux/macOS):

```bash
cd PTTKGT/source
chmod +x run_tests.sh
./run_tests.sh
```

Script này sẽ:
- Chạy DP trên tất cả các instance trong `../data/`
- Ghi kết quả vào file `results.csv`
- Hiển thị progress

## 📤 Định dạng Output

### Output mẫu:

```
+====================================+
|           KET QUA KNAPSACK         |
+====================================+
| Cac mon hang duoc chon:            |
| #1(P:50,C:10) #3(P:140,C:30) 
+------------------------------------+
| Tong loi nhuan: 190
| Tong chi phi:   40/50
| Thoi gian:      1 ms
+====================================+
```

**Giải thích:**
- **Cac mon hang duoc chon**: Danh sách các items được chọn với format `#ID(P:profit,C:cost)`
- **Tong loi nhuan**: Tổng lợi nhuận tối đa đạt được
- **Tong chi phi**: Tổng chi phí của các items được chọn / Budget
- **Thoi gian**: Thời gian chạy tính bằng milliseconds

## ⚙️ Thông số kỹ thuật

### Giới hạn:
- **MAXM = 500**: Số lượng items tối đa
- **Memory limit = 800MB**: Giới hạn bộ nhớ cho bảng DP
- **Budget**: Không giới hạn (nhưng Budget lớn sẽ tốn nhiều bộ nhớ)

### Độ phức tạp:
- **Thời gian**: O(M × Budget)
- **Không gian**: O(M × Budget)

### Công thức tính bộ nhớ:
```
Bộ nhớ cần = (M + 1) × (Budget + 1) × 8 bytes
```

**Ví dụ:**
- M = 100, Budget = 1000 → ~800KB
- M = 500, Budget = 10000 → ~40MB
- M = 500, Budget = 100000 → ~400MB

## ⚠️ Lưu ý quan trọng

1. **Budget quá lớn**: Nếu Budget rất lớn (>100000), chương trình có thể từ chối chạy do vượt quá giới hạn bộ nhớ. Trong trường hợp này, nên dùng:
   - DP 1D (space-optimized)
   - Branch and Bound
   - Heuristic algorithms

2. **Số lượng items**: Nếu M > 500, cần tăng `MAXM` trong `types.hpp` và recompile.

3. **File không tồn tại**: Chương trình sẽ báo lỗi và thoát nếu không tìm thấy file input.

4. **Format sai**: Nếu file input có format sai, chương trình sẽ báo lỗi cụ thể.

## 🧪 Kiểm tra tính đúng đắn

Để kiểm tra thuật toán DP cho kết quả đúng, bạn có thể:

1. **So sánh với kết quả thủ công** trên test case nhỏ
2. **Chạy với các test case đã biết kết quả**
3. **Kiểm tra ràng buộc**: Tổng cost ≤ Budget

**Ví dụ kiểm tra với instance_small.txt:**
```
Input:
1 50 10
2 60 20
3 140 30
4 60 10
5 70 20
Budget 50

Expected: Chọn items #1 (cost=10) và #3 (cost=30) → Total profit = 190
```

## 📊 Dataset Marketing

Thư mục `data/marketing_datasets/` chứa các dataset thực tế mô phỏng các tình huống:

- **ecommerce.txt**: Tối ưu quảng cáo cho e-commerce
- **facebook_ads.txt**: Chọn chiến dịch Facebook Ads
- **local_business.txt**: Quảng cáo cho doanh nghiệp địa phương
- **multi_platform.txt**: Quảng cáo đa nền tảng
- **startup.txt**: Tối ưu ngân sách cho startup

## 🔧 Troubleshooting

### Lỗi: "required memory too large"
- **Nguyên nhân**: Budget quá lớn
- **Giải pháp**: Dùng dataset nhỏ hơn hoặc tăng MEM_LIMIT trong `dp_knapsack.cpp`

### Lỗi: "exceed MAXM"
- **Nguyên nhân**: Số lượng items > 500
- **Giải pháp**: Tăng `MAXM` trong `types.hpp` và recompile

### Lỗi: "cannot open input file"
- **Nguyên nhân**: Đường dẫn file sai
- **Giải pháp**: Kiểm tra đường dẫn tương đối từ thư mục `source/`

### Lỗi: "allocation failed"
- **Nguyên nhân**: Hết RAM
- **Giải pháp**: Đóng các ứng dụng khác hoặc dùng dataset nhỏ hơn

## 📝 Tác giả & License

Dự án này được phát triển cho môn học Phân tích và Thiết kế Thuật toán.

## 🔗 Tài liệu tham khảo

- [0/1 Knapsack Problem - Wikipedia](https://en.wikipedia.org/wiki/Knapsack_problem)
- [Dynamic Programming - GeeksforGeeks](https://www.geeksforgeeks.org/0-1-knapsack-problem-dp-10/)

---

**Chúc bạn sử dụng thành công! 🎉**
