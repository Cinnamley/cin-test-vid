# 123 · Dream V.1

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

## Chữ trong không gian 3D

Trong film.cpp, Film::type đặt chữ trên mặt cong theo từng cảnh. Hàm world biến đổi tọa độ từng ký tự trước khi Film::proj chiếu chúng qua cùng máy quay với vật thể. Hai dòng nằm ở hai độ sâu khác nhau. Vòng sáng đi phía sau rồi vòng ra trước chữ ở các cảnh có quỹ đạo. Chữ đi qua các vật thể ngay trong câu hát. Bướm thuộc lớp cảnh nền.

- Chỉnh độ cong bằng bendAxis, độ sâu từng dòng bằng lineZ và biên độ tiến lùi bằng depth.
- Chỉnh độ dày giả lập bằng khoảng cách từ mặt chữ đến rear. Nét chữ dùng ảnh khoảng cách có dấu và các lớp chiếu lệch, không cần mô hình 3D bên ngoài.
- Để xem thử các góc máy và đoạn đếm, chạy `bash render.sh "123 (the longest dream).mp3" 1280 60 60 77 depth.mp4`.

## Vật thể che chữ

Film::proj lưu nghịch đảo khoảng cách theo trục nhìn. Film::fill và Film::line ghi độ sâu và sắc độ của các bề mặt được chọn vào depthMap và material. Film::type so sánh từng điểm ảnh của ký tự với các bề mặt này và tạo bóng tiếp xúc lệch về bên phải phía dưới.

- Vòng kim loại, song lồng, sợi chỉ, các mảnh pha lê và dải xoắn tham gia phép thử độ sâu. Mây, thành phố, bướm và các chi tiết trang trí nhỏ được vẽ theo lớp.
- Film::veil tạo pha lê và dải xoắn. Film::shafts lấy mẫu vùng sáng ở độ phân giải thấp để tạo tia sáng. Film::post thêm vệt sáng ngang theo hai hướng.
- Chỉnh pull trong Film::type để thay đổi độ gần của chữ khi đọc. Giá trị lớn hơn đưa chữ ra trước nhiều vật thể hơn.

Kiểm thử thứ tự che khuất mà không cần nhạc hoặc phông chữ bằng lệnh sau.

```bash
g++ -std=c++17 -O2 -fopenmp test_depth.cpp -o /tmp/check-depth && /tmp/check-depth
```

## Dựng cảnh trong Dream V.1

Tệp sets.inc chứa bốn môi trường mới. Trong camera.txt, cột đầu tiên đặt thời điểm cắt cảnh và cột thứ hai chọn môi trường.

| Mã | Cảnh | Mốc xem thử |
| --- | --- | --- |
| 7 | Mặt hồ phản chiếu chữ và bầu trời, chuyển từ xanh sang màu bình minh | 02:30–02:44 |
| 8 | Hai cầu thang xoắn quanh trục sáng, có kiểm tra độ sâu | 01:07–01:11 |
| 9 | Mặt đồng hồ kính màu, kim chạy theo nhịp | 00:00–00:07 |
| 10 | Nhìn dọc khoảng trống giữa các tòa nhà | 01:56–02:02 |

Hàm cut trong sets.inc đặt các chuyển cảnh theo thời gian tuyệt đối. Đoạn piano tách phím trong film.cpp bắt đầu ở 03:02.62. Trong timing.py, bảng cuts tách 18 câu thành các cụm ngắn ở mốc phụ. Mọi mốc chính và thứ tự từ vẫn bám theo score.txt.

Sau khi thay đổi cảnh, chạy `python3 test_edit.py` để kiểm tra dòng thời gian và dựng thử từng môi trường. Cần các gói dựng đã liệt kê ở trên. Chương trình thử dùng thư mục tạm, không cần MP3.

## Kiểm tra đồng hồ

Bản V.1 dùng 85 cảnh. Khi có lời, đồng hồ và chữ chia hai phía của khung hình. Camera di chuyển xuyên qua các cụm lời và giữ nhịp theo score.txt. Kim dài chuyển động theo nhịp, kim ngắn quay cùng chiều với tốc độ bằng 1/12. Mặt số, kim và chốt đều dùng Film::dialPoint để chiếu cùng một mặt phẳng qua camera.

Chạy lệnh sau từ thư mục dự án để kiểm tra vị trí chốt, đường tâm hai kim và điểm ảnh trên thân kim. Phép thử dùng độ rộng 640 pixel và 60 khung hình mỗi giây. Khi hai kim trùng nhau, phép thử chỉ kiểm tra chốt.

```bash
g++ -std=c++17 -O2 -fopenmp test_clock.cpp -o /tmp/check-clock && /tmp/check-clock
```
