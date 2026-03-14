import serial
import csv
import time
import subprocess
import sys
import os  # Thêm thư viện này để kiểm tra file

# ==== CONFIG ====
PORT = "COM5"          # Cổng COM của bạn
BAUDRATE = 115200
OUTPUT_FILE = "flowrate15uL.csv"

def flash_esp():
    """Hàm gọi lệnh idf.py để nạp chương trình trước khi đọc serial"""
    print(f"[*] Bắt đầu nạp chương trình (flash) vào {PORT}...")
    cmd = f"idf.py -p {PORT} flash"
    
    try:
        subprocess.run(cmd, check=True, shell=True)
        print("[*] Nạp chương trình thành công! Chờ ESP khởi động lại...\n")
        time.sleep(2)  
    except subprocess.CalledProcessError:
        print("[!] Lỗi: Không thể nạp chương trình. Vui lòng kiểm tra lại code C hoặc cáp kết nối.")
        sys.exit(1)

def main():
    # Kiểm tra xem có gõ chữ "skip" không
    if "skip" not in sys.argv:
        flash_esp()
    else:
        print("[*] Đã bỏ qua bước nạp code, tiến hành đọc Serial luôn...\n")

    try:
        with serial.Serial(PORT, BAUDRATE, timeout=1) as ser:
            print(f"[*] Đã kết nối tới {PORT}. Đang GHI NỐI TIẾP dữ liệu vào {OUTPUT_FILE}...\n")
            
            # Kiểm tra xem file đã tồn tại và có dữ liệu chưa
            file_exists = os.path.isfile(OUTPUT_FILE) and os.path.getsize(OUTPUT_FILE) > 0

            # QUAN TRỌNG: Đổi mode="w" thành mode="a" (Append)
            with open(OUTPUT_FILE, mode="a", newline="", encoding="utf-8") as file:
                writer = csv.writer(file)
                
                # Chỉ ghi Header nếu đây là file mới hoàn toàn
                if not file_exists:
                    writer.writerow(["time(s)", "target_flow", "actual_flow", "target_vol", "actual_vol", "ref_pos", "act_pos"])

                try:
                    while True:
                        line = ser.readline().decode("utf-8", errors="ignore").strip()

                        if not line:
                            continue

                        try:
                            parts = line.split()
                            
                            if len(parts) != 7:
                                continue

                            t = float(parts[0])
                            target_flowrate = float(parts[1])
                            actual_flowrate = float(parts[2])
                            target_volume = float(parts[3])
                            actual_volume = float(parts[4])
                            ref_position = float(parts[5])
                            actual_position = float(parts[6])

                            # Ghi dữ liệu mới vào cuối file CSV
                            writer.writerow([t, target_flowrate, actual_flowrate, target_volume, actual_volume, ref_position, actual_position])
                            file.flush() 

                            print(f"Time: {t:.2f}s | Flow (SP/ACT): {target_flowrate:.1f}/{actual_flowrate:.1f} | Vol: {target_volume:.1f}/{actual_volume:.1f} | Pos: {ref_position:.1f}/{actual_position:.1f}")

                        except ValueError:
                            continue

                except KeyboardInterrupt:
                    print("\n[*] Đã dừng ghi dữ liệu bởi người dùng (Ctrl+C). File CSV đã được lưu an toàn.")

    except serial.SerialException as e:
        print(f"[!] Không thể mở cổng {PORT}. Chi tiết: {e}")
        sys.exit(1)

if __name__ == "__main__":
    main()