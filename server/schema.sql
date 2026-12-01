/* tao bang luu tru du lieu do sang cua cac thiet bi gom:
    - id: ma so duy nhat cua ban ghi, tu dong tang
    - device_id: ma so cua thiet bi gui du lieu
    - lux: do sang do boi thiet bi gui len
    - received_at: thoi diem nhan du lieu tren server, mac dinh la thoi diem hien tai 
*/
CREATE TABLE IF NOT EXISTS light_readings (
    id          BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    device_id   TEXT             NOT NULL,
    lux         DOUBLE PRECISION NOT NULL CHECK (lux >= 0),
    received_at TIMESTAMPTZ      NOT NULL DEFAULT now()   
);

/* tao index de tim kiem nhanh hon theo device_id va thoi diem nhan du lieu */
CREATE INDEX IF NOT EXISTS idx_readings_device_time
    ON light_readings (device_id, received_at DESC);
CREATE INDEX IF NOT EXISTS idx_readings_time
    ON light_readings (received_at DESC);
