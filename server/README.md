# Light IoT: ESP32 + BH1750 -> WiFi/HTTP -> server.py -> PostgreSQL

```
ESP32 (BH1750) --WiFi, HTTP POST--> server.py (may tinh) --> PostgreSQL (cung may tinh)
      |
      +-- cap USB vao may tinh chi de nap firmware va xem log
```

# 1. Cai PostgreSQL

-`brew install postgresql@18 && brew services start postgresql@18`


# 2. Tao user + database (1 lan)

- psql -U postgres -f setup_db.sql

Bảng light_readings được tạo tự động ở lần chạy đầu. Lần sau chỉ cần - source .venv/bin/activate rồi - python server.py.


# 3. Chay server

- pip install -r requirements.txt
- python server.py

Neu doi user/mat khau/ten DB: `export DATABASE_URL=postgresql://ten_user:pass@localhost:5432/ten_db`


# 4. Cau hinh firmware

- ESP32 gui qua WiFi nen KHONG dung `localhost`, phai dung IP LAN cua may tinh:
- `ipconfig getifaddr en0`
- `idf.py menuconfig` -> Light IoT Configuration -> Server URL = `http://<IP>:8000/api/readings`
- May tinh va ESP32 phai cung mang WiFi. Nen dat IP tinh (hoac DHCP reservation) cho may tinh de IP khong doi.

- idf.py build flash monitor


# 5. Kiem tra

- curl http://localhost:8000/
- curl "http://localhost:8000/api/readings?limit=5"


- psql -U ten_user -d ten_db -h localhost -c "SELECT * FROM light_readings ORDER BY id DESC LIMIT 5;" 
- dien pass

-- 10 bản ghi mới nhất
SELECT * FROM light_readings ORDER BY id DESC LIMIT 10;

-- Tổng số bản ghi
SELECT count(*) FROM light_readings;

-- Một khoảng thời gian
SELECT * FROM light_readings
WHERE received_at BETWEEN '2026-11-28 08:00+07' AND '2026-11-28 12:00+07'
ORDER BY received_at;

-- 1 giờ gần nhất: trung bình / thấp nhất / cao nhất
SELECT round(avg(lux)::numeric, 2) AS avg_lux, min(lux) AS min_lux, max(lux) AS max_lux, count(*) AS n
FROM light_readings WHERE received_at > now() - interval '1 hour';

-- Trung bình theo từng giờ
SELECT date_trunc('hour', received_at AT TIME ZONE 'Asia/Ho_Chi_Minh') AS gio,
       round(avg(lux)::numeric, 2) AS avg_lux, count(*) AS n
FROM light_readings GROUP BY 1 ORDER BY 1 DESC LIMIT 24;


# 6. Xoa du lieu

-- DELETE FROM light_readings WHERE received_at < now() - interval '7 days';
-- TRUNCATE light_readings RESTART IDENTITY;   -- xóa hết

