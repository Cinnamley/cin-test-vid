# 123 · Dream VI

Engine dựng motion graphics C++17 cho bản thu dài 3 phút 33 giây. Mỗi khung hình được tính theo thời gian tuyệt đối. FFmpeg ghép nhạc từ MP3 trên máy bạn.

## Dựng trên Ubuntu hoặc WSL2

Đặt bản nhạc gốc tên `123 (the longest dream).mp3` cạnh render.sh. Cài các gói và xuất một đoạn thử có hai giọng chồng nhau.

```bash
sudo apt install g++ ffmpeg python3-numpy python3-scipy python3-pil
bash render.sh "123 (the longest dream).mp3" 960 30 120 126 sample.mp4
```

Chạy `bash render.sh` để xuất toàn bài ra export.mp4 ở 1920 × 1080, 60 fps. Các đối số lần lượt là đường dẫn MP3, chiều rộng, fps, giây đầu, giây cuối và tên file mới. Đặt JOBS=3 trước lệnh để giảm số luồng. Lần chạy đầu tạo hai tệp đệm glyph và sky. Xóa chúng khi thay phông hoặc sửa asset.py.

## Biên tập Dream VI

Bản dựng dùng 56 mốc hình và 429 mốc chữ, gồm cả số và tiêu đề. Engine chỉ nhận thời gian của khung hình. FFmpeg ghép nhạc sau khi tính hình.

- morph.txt ghi giây, dạng hình, bảng màu, tỉ lệ và góc máy tích lũy theo độ. Hai đầu của mỗi khoảng có cùng chỉ số đỉnh. Có thể đổi một mốc để sửa đường chuyển động đi vào và ra khỏi mốc đó.
- morph.inc nội suy 24 cánh theo từng mặt cắt. Các dạng 0–6 lần lượt là mặt đồng hồ kính màu Dream V, hoa, tinh thể, đường hầm, dải gấp, lụa và lồng. Góc máy có thêm chuyển động liên tục theo thời gian. Giá trị accent là đường cong quanh mốc biên tập.
- words.txt ghi chỉ số câu trong lyrics.txt tính từ 0, vị trí từ, giây bắt đầu và chữ. Mốc trong câu được ước lượng từ độ dài phát âm và điểm khởi âm gần nhất trên bản phối. Chúng chưa được kiểm chứng bằng giọng hát tách riêng. Sửa cột thứ ba để chỉnh thời điểm nhấn từng từ.
- lyrics.txt chứa mốc vào câu, kiểu chữ và nội dung. Dấu | tách hai hàng. Nếu đổi nội dung, cập nhật cả words.txt. timing.py tạo lại lyrics.txt và 123.lrc từ score.txt.
- film.cpp xử lý kiểu chữ, chuyển động vào ra, ánh sáng và màu. camera.txt và sets.inc lưu dữ liệu của V.1 để tham khảo. Dòng dựng chính trong morph.inc không gọi chuyển cảnh cũ.
- Mỗi thư mục phông có giấy phép SIL OFL riêng.

Chạy `python3 validate.py` để kiểm tra từ và mốc. Chạy `python3 test_edit.py` để kiểm tra các cặp khung hình quanh những mốc tạo hình và tính nhất quán khi tua.
