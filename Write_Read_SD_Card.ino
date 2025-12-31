#include "FS.h"
#include "SD.h"
#include "SPI.h"


// --- Cấu hình chân ---
#define SD_CS   33
#define SD_SCK  18
#define SD_MISO 19
#define SD_MOSI 23


SPIClass vspi(VSPI);


// --- Hàm readFile ---
void readFile(fs::FS &fs, const char * path){
  Serial.printf("Đang đọc file: %s\n", path);


  // Mặc định fs.open là FILE_READ
  File file = fs.open(path);
  if(!file){
    Serial.println("-> Lỗi: Không mở được file để đọc!");
    return;
  }


  Serial.println("-> Nội dung file:");
  while(file.available()){
    Serial.write(file.read());
  }
  file.close();
  Serial.println("\n-> Đã đọc xong.");
}


// --- Hàm writeFile (Để tạo file) ---
void writeFile(fs::FS &fs, const char * path, const char * message){
  Serial.printf("Đang ghi file: %s\n", path);


  File file = fs.open(path, FILE_WRITE);
  if(!file){
    Serial.println("-> Lỗi: Không mở được file để ghi!");
    return;
  }
  if(file.print(message)){
    Serial.println("-> Ghi thành công");
  } else {
    Serial.println("-> Ghi thất bại");
  }
  file.close();
}


// Hàm ghi tiếp dữ liệu vào cuối file (không xóa dữ liệu cũ)
void appendFile(fs::FS &fs, const char * path, const char * message){
  Serial.printf("Đang ghi nối tiếp vào file: %s\n", path);

  File file = fs.open(path, FILE_APPEND);
  if(!file){
    Serial.println("- Lỗi: Không mở được file để ghi tiếp");
    return;
  }
  if(file.print(message)){
    Serial.println("- Đã ghi nối tiếp thành công");
  } else {
    Serial.println("- Ghi thất bại");
  }
  file.close();
}


void setup() {
  Serial.begin(115200);
  delay(1000); // Đợi serial ổn định


  // Khởi tạo VSPI
  vspi.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);


  // Khởi tạo SD với vspi
  if (!SD.begin(SD_CS, vspi)) {
    Serial.println("Lỗi: Không nhận thẻ SD (Card Mount Failed)");
    return;
  }
 
  uint8_t cardType = SD.cardType();
  if(cardType == CARD_NONE){
    Serial.println("Lỗi: Không có thẻ SD được gắn vào");
    return;
  }

  Serial.println("SD Init OK. Bắt đầu test...");


  // BƯỚC 1: Dùng writeFile -> Tạo mới file và ghi dòng đầu tiên
  // Nếu file đã có dữ liệu cũ, nó sẽ bị XÓA SẠCH tại bước này.
  writeFile(SD, "/nhatky.txt", "Dong 1: Bat dau khoi dong.\r\n");


  // BƯỚC 2: Dùng appendFile -> Ghi thêm dòng thứ 2
  appendFile(SD, "/nhatky.txt", "Dong 2: WiFi da ket noi.\r\n");


  // BƯỚC 3: Dùng appendFile -> Ghi thêm dòng thứ 3
  appendFile(SD, "/nhatky.txt", "Dong 3: Nhiet do la 30C.\r\n");


  // BƯỚC 4: Đọc lại để kiểm tra
  // Kết quả mong đợi: Bạn sẽ thấy cả 3 dòng xuất hiện.
  readFile(SD, "/nhatky.txt");
}


void loop() {
  // Không làm gì cả
}
