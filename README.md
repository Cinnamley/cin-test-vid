# 123 · Dream II

Engine dựng motion graphics C++17 cho bản thu dài 3 phút 33 giây. Mỗi khung hình được tính theo thời gian tuyệt đối. FFmpeg ghép nhạc từ MP3 trên máy bạn.

## Dựng trên Ubuntu hoặc WSL2

Đặt bản nhạc gốc tên `123 (the longest dream).mp3` cạnh render.sh. Cài các gói và xuất một đoạn thử có hai giọng chồng nhau.

```bash
sudo apt install g++ ffmpeg python3-numpy python3-scipy python3-pil
bash render.sh "123 (the longest dream).mp3" 960 30 120 126 sample.mp4
```

Chạy `bash render.sh` để xuất toàn bài ra export.mp4 ở 1920 × 1080, 60 fps. Các đối số lần lượt là đường dẫn MP3, chiều rộng, fps, giây đầu, giây cuối và tên file mới. Đặt JOBS=3 trước lệnh để giảm số luồng. Lần chạy đầu tạo hai tệp đệm glyph và sky. Xóa chúng khi thay phông hoặc sửa asset.py.

## Biên tập

- film.cpp chứa các cảnh, hiệu ứng, máy quay và chuyển động chữ.
- camera.txt ghi giây, mã nền, vật thể, màu, góc đầu và cuối, zoom đầu và cuối, độ lệch ngang và dọc.
- lyrics.txt ghi giây, kiểu chữ từ 0 đến 10 và nội dung. Dấu | chia dòng và dấu - dành cho khoảng không lời. Hỗ trợ ASCII in được và Å, å. Giữ mốc 0 và 214 ở hai đầu.
- 123.lrc chứa 57 dòng lời. Chạy `python3 timing.py` để tái tạo 123.lrc và lyrics.txt từ score.txt cùng các mốc chia cụm. Thao tác này ghi đè hai tệp.
- Mỗi thư mục phông trong fonts có giấy phép SIL OFL riêng.
