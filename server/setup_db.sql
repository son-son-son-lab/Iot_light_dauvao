--   psql -U postgres -f setup_db.sql
-- DOI mat khau neu muon, va nho doi dung trong DATABASE_URL cua server.

CREATE ROLE son WITH LOGIN PASSWORD '1';
CREATE DATABASE light_iot_son OWNER son;
\c light_iot_son
GRANT ALL ON SCHEMA public TO son;