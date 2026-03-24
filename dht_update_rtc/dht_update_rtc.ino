/* Sử dụng LVGL với Arduino cần một số bước bổ sung:
 * Hãy đọc tài liệu tại: https://docs.lvgl.io/master/get-started/platforms/arduino.html */
#include <lvgl.h>
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>
#include <RTClib.h>
#include <DHT.h>
#include <EEPROM.h>
#include "ui.h"
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>
#include <addons/RTDBHelper.h>

static const uint16_t screenWidth = 480;
static const uint16_t screenHeight = 320;
#define DRAW_BUF_SIZE (screenWidth * screenHeight / 40)
static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf;

const char *ssid = "Ngocthien";
const char *password = "12345678!";
String APIKEY = "79d1ec3159c803b48816358711686c12";
String CityID = "1580578";
String str_Weather_Main, str_Weather_Icon, str_Weather_Description;
String jsonBuffer;

// // Thông tin Firebase
// #define FIREBASE_HOST "calendar-d4655-default-rtdb.firebaseio.com"
// #define FIREBASE_AUTH "BRuqr9tOYCp4hSMXImpeEktI8KE9OVvlFJYU7NDS"
// // Khởi tạo Firebase
// FirebaseData firebaseData;
// FirebaseAuth auth;
// FirebaseConfig config;
// String path = "/";


#define API_KEY "AIzaSyAxQ0-CBzsyJKGovMkVBq2R-iR6JjCmZc4"               // 👉 copy từ Firebase project settings
#define DATABASE_URL "https://todo-fbf97-default-rtdb.firebaseio.com/"  // 👉 copy từ Realtime Database URL

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;





#define INTERVAL_UPDATING_WEATHER_DATA 300
#define DHTPIN 15
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
RTC_DS1307 rtc;
TFT_eSPI tft = TFT_eSPI(screenWidth, screenHeight);

#define EEPROM_SIZE 512
#define MAX_TASKS 10
#define MAX_TASK_LEN 30
#define MAX_DATETIME_LEN 20

// Các thành phần giao diện công việc
static lv_obj_t *ta;
static lv_obj_t *btn_add;
static lv_obj_t *list_cont;
static lv_obj_t *kb;
static lv_obj_t *popup;
static lv_obj_t *edit_ta;
static lv_obj_t *save_btn;
static lv_obj_t *cancel_btn;
static lv_obj_t *active_label;
static lv_obj_t *edit_kb;
static lv_obj_t *datetime_popup;
static lv_obj_t *dt_confirm_btn, *dt_cancel_btn;


// Các thành phần giao diện từ ui.h
extern lv_obj_t *ui_Label20;
extern lv_obj_t *ui_Label1;
extern lv_obj_t *ui_Label4;
extern lv_obj_t *ui_Label5;
extern lv_obj_t *ui_Label7;
extern lv_obj_t *ui_Label8;
extern lv_obj_t *ui_Image11;
extern lv_obj_t *ui_Calendar2;

LV_IMG_DECLARE(ui_img_icon_01n_72p_png);
LV_IMG_DECLARE(ui_img_icon_02d_72p_png);
LV_IMG_DECLARE(ui_img_icon_02n_72p_png);
LV_IMG_DECLARE(ui_img_icon_03d_03n_72p_png);
LV_IMG_DECLARE(ui_img_icon_04d_04n_72p_png);
LV_IMG_DECLARE(ui_img_icon_09d_09n_72p_png);
LV_IMG_DECLARE(ui_img_icon_10d_72p_png);
LV_IMG_DECLARE(ui_img_icon_10n_72p_png);
LV_IMG_DECLARE(ui_img_icon_11d_11n_72p_png);
LV_IMG_DECLARE(ui_img_icon_13d_13n_72p_png);
LV_IMG_DECLARE(ui_img_icon_50d_50n_72p_png);

float temp_Val;
float humd_Val;
bool sta_Read_Sensor;
int cnt = 0;
unsigned long previousMillis = 0;
const long interval = 2000;
uint32_t lastTick = 0;
uint32_t delayMS;
char daysOfTheWeek[7][12] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
char namesOfMonths[13][6] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec", "Error" };
uint32_t d_year;
uint32_t d_month, d_day;
int daysOfTheWeek_Val;
int t_hour, t_minute, t_second;

// Khai báo hàm
void update_UI();
static void create_task_ui();
static void create_popup_ui();
static void create_datetime_popup_ui();
static void add_task_cb(lv_event_t *e);
static void pencil_event_cb(lv_event_t *e);
static void bell_event_cb(lv_event_t *e);
static void delete_task_cb(lv_event_t *e);
static void save_popup_cb(lv_event_t *e);
static void cancel_popup_cb(lv_event_t *e);
static void ta_event_cb(lv_event_t *e);
static void dt_confirm_cb(lv_event_t *e);
static void dt_cancel_cb(lv_event_t *e);
static void save_tasks_to_eeprom();
static void load_tasks_from_eeprom();
static void bell_main_cb(lv_event_t *e);

// Xử lý hiển thị
void my_disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);
  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.pushColors((uint16_t *)&color_p->full, w * h, true);
  tft.endWrite();
  lv_disp_flush_ready(disp_drv);
}

// Đọc cảm ứng
void my_touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data) {
  uint16_t touchX, touchY;
  bool touched = tft.getTouch(&touchX, &touchY, 600);
  data->state = touched ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
  if (touched) {
    data->point.x = touchX;
    data->point.y = touchY;
    Serial.print("Data x ");
    Serial.println(touchX);
    Serial.print("Data y ");
    Serial.println(touchY);
  }
}

// Xử lý sự kiện lịch
static void event_handler(lv_event_t *e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t *obj = lv_event_get_current_target(e);
  if (code == LV_EVENT_VALUE_CHANGED) {
    lv_calendar_date_t date;
    if (lv_calendar_get_pressed_date(obj, &date)) {
      LV_LOG_USER("Clicked date: %02d.%02d.%d", date.day, date.month, date.year);
    }
  }
}

// Lấy dữ liệu từ cảm biến DHT11
void get_DHT11_Sensor_Data() {
  humd_Val = dht.readHumidity();
  temp_Val = dht.readTemperature();
  if (isnan(humd_Val) || isnan(temp_Val)) {
    Serial.println("Không đọc được từ cảm biến DHT11!");
    humd_Val = 0;
    temp_Val = 0.0;
    sta_Read_Sensor = false;
  } else {
    sta_Read_Sensor = true;
  }
  String tempString = String(temp_Val, 1);
  lv_label_set_text(ui_Label4, tempString.c_str());
  String humString = String(humd_Val, 1);
  lv_label_set_text(ui_Label5, humString.c_str());
  Serial.print("Độ ẩm: ");
  Serial.print(humString);
  Serial.print("% | Nhiệt độ: ");
  Serial.print(temp_Val);
  Serial.println("°C ");
}

// Cập nhật nhiệt độ và độ ẩm
void update_Temperature_Humidity() {
  get_DHT11_Sensor_Data();
}

// Lấy ngày giờ từ RTC
void get_DateTime() {
  DateTime now = rtc.now();
  d_year = now.year();
  d_month = now.month();
  if (d_month > 12 || d_month < 1) d_month = 13;
  d_day = now.day();
  String fulldate = String(d_day) + " " + String(namesOfMonths[d_month - 1]) + "\n" + String(daysOfTheWeek[daysOfTheWeek_Val]) + "\n" + String(d_year);
  lv_label_set_text(ui_Label20, fulldate.c_str());
  daysOfTheWeek_Val = now.dayOfTheWeek();
  if (daysOfTheWeek_Val > 6 || daysOfTheWeek_Val < 0) daysOfTheWeek_Val = 7;
  t_hour = now.hour();
  t_minute = now.minute();
  t_second = now.second();
  char fulltime[10];
  sprintf(fulltime, "%d:%02d:%02d", t_hour, t_minute, t_second);
  lv_label_set_text(ui_Label1, fulltime);
}

// Kết nối WiFi
void connecting_To_WiFi() {
  Serial.println("-------------Chế độ WiFi");
  Serial.println("Chế độ WiFi: STA");
  WiFi.mode(WIFI_STA);
  Serial.println("-------------");
  delay(1000);
  Serial.println("-------------Kết nối");
  Serial.print("Đang kết nối tới ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  int connecting_process_timed_out = 40;
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
    if (connecting_process_timed_out > 0) connecting_process_timed_out--;
    if (connecting_process_timed_out == 0) {
      Serial.println("Không thể kết nối WiFi. ESP32 sẽ khởi động lại.");
      Serial.println("-------------");
      delay(1000);
      ESP.restart();
    }
  }
  Serial.println("WiFi đã kết nối");
  Serial.print("Kết nối thành công tới: ");
  Serial.println(ssid);
  Serial.println("-------------");
  delay(1000);
}

// Lấy dữ liệu từ OpenWeatherMap
void get_Data_from_OpenWeatherMap() {
  Serial.println("-------------");
  Serial.println("Đang lấy dữ liệu thời tiết từ OpenWeatherMap...");
  if (WiFi.status() == WL_CONNECTED) {
    String serverPath = "http://api.openweathermap.org/data/2.5/weather?id=" + CityID + "&units=metric&APPID=" + APIKEY;
    jsonBuffer = httpGETRequest(serverPath.c_str());
    Serial.println("Dữ liệu thời tiết dạng JSON:");
    Serial.println(jsonBuffer);
    JSONVar myObject = JSON.parse(jsonBuffer);
    if (JSON.typeof(myObject) == "undefined") {
      Serial.println("Phân tích JSON thất bại!");
      return;
    }
    str_Weather_Main = JSON.stringify(myObject["weather"][0]["main"]);
    str_Weather_Main.replace("\"", "");
    str_Weather_Icon = JSON.stringify(myObject["weather"][0]["icon"]);
    str_Weather_Icon.replace("\"", "");
    str_Weather_Description = JSON.stringify(myObject["weather"][0]["description"]);
    str_Weather_Description.replace("\"", "");
    Serial.println("Thời tiết chính: " + str_Weather_Main);
    Serial.println("Biểu tượng thời tiết: " + str_Weather_Icon);
    Serial.println("Mô tả thời tiết: " + str_Weather_Description);
    Serial.println("-------------");
  } else {
    Serial.println("WiFi bị ngắt kết nối");
    Serial.println("-------------");
  }
}

// Yêu cầu HTTP GET
String httpGETRequest(const char *serverName) {
  WiFiClient client;
  HTTPClient http;
  http.begin(client, serverName);
  int httpResponseCode = http.GET();
  String payload = "{}";
  if (httpResponseCode > 0) {
    Serial.print("Mã phản hồi HTTP: ");
    Serial.println(httpResponseCode);
    payload = http.getString();
  } else {
    Serial.print("Mã lỗi: ");
    Serial.println(httpResponseCode);
  }
  http.end();
  return payload;
}

// Cập nhật dữ liệu thời tiết
void update_Weather_Data() {
  get_Data_from_OpenWeatherMap();
  if (str_Weather_Icon == "01d") {
    lv_img_set_src(ui_Image11, &ui_img_icon_01d_72p_png);
  } else if (str_Weather_Icon == "01n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_01n_72p_png);
  } else if (str_Weather_Icon == "02d") {
    lv_img_set_src(ui_Image11, &ui_img_icon_02d_72p_png);
  } else if (str_Weather_Icon == "02n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_02n_72p_png);
  } else if (str_Weather_Icon == "03d" || str_Weather_Icon == "03n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_03d_03n_72p_png);
  } else if (str_Weather_Icon == "04d" || str_Weather_Icon == "04n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_04d_04n_72p_png);
  } else if (str_Weather_Icon == "09d" || str_Weather_Icon == "09n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_09d_09n_72p_png);
  } else if (str_Weather_Icon == "10d") {
    lv_img_set_src(ui_Image11, &ui_img_icon_10d_72p_png);
  } else if (str_Weather_Icon == "10n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_10n_72p_png);
  } else if (str_Weather_Icon == "11d" || str_Weather_Icon == "11n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_11d_11n_72p_png);
  } else if (str_Weather_Icon == "13d" || str_Weather_Icon == "13n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_13d_13n_72p_png);
  } else if (str_Weather_Icon == "50d" || str_Weather_Icon == "50n") {
    lv_img_set_src(ui_Image11, &ui_img_icon_50d_50n_72p_png);
  }
  lv_label_set_text(ui_Label8, str_Weather_Description.c_str());
  lv_label_set_text(ui_Label7, str_Weather_Main.c_str());
}

// Gỡ lỗi Serial
#if LV_USE_LOG != 0
void my_print(const char *buf) {
  Serial.printf(buf);
  Serial.flush();
}
#endif

// Cập nhật giao diện
void update_UI() {
  lv_timer_handler();
}

// Tạo giao diện quản lý công việc
static void create_task_ui() {
  lv_obj_t *scr = lv_obj_create(NULL);  // Tạo màn hình mới
  lv_scr_load(scr);

  list_cont = lv_obj_create(scr);
  lv_obj_set_size(list_cont, 470, 220);
  lv_obj_align(list_cont, LV_ALIGN_CENTER, 0, 30);
  lv_obj_set_scroll_dir(list_cont, LV_DIR_VER);
  lv_obj_set_scrollbar_mode(list_cont, LV_SCROLLBAR_MODE_AUTO);
  lv_obj_set_layout(list_cont, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(list_cont, LV_FLEX_FLOW_COLUMN);

  ta = lv_textarea_create(scr);
  lv_obj_set_size(ta, 240, 40);
  lv_obj_align(ta, LV_ALIGN_TOP_MID, -40, 10);
  lv_textarea_set_placeholder_text(ta, "Add task");
  lv_textarea_set_one_line(ta, true);
  lv_textarea_set_cursor_click_pos(ta, true);
  lv_obj_add_event_cb(ta, ta_event_cb, LV_EVENT_ALL, NULL);

  btn_add = lv_btn_create(scr);
  lv_obj_set_size(btn_add, 80, 40);
  lv_obj_align_to(btn_add, ta, LV_ALIGN_OUT_RIGHT_MID, 0, 0);
  lv_obj_t *lbl = lv_label_create(btn_add);
  lv_label_set_text(lbl, "Add");
  lv_obj_add_event_cb(btn_add, add_task_cb, LV_EVENT_CLICKED, NULL);

  kb = lv_keyboard_create(scr);
  lv_obj_set_size(kb, screenWidth, 120);
  lv_obj_align(kb, LV_ALIGN_BOTTOM_MID, 0, 0);
  lv_keyboard_set_textarea(kb, ta);
  lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);

  // // Nút quay lại màn hình chính  xóa bỏ
  // lv_obj_t *back_btn = lv_btn_create(scr);
  // lv_obj_set_size(back_btn, 80, 40);
  // lv_obj_align(back_btn, LV_ALIGN_TOP_LEFT, 10, 10);
  // lv_obj_t *back_lbl = lv_label_create(back_btn);
  // lv_label_set_text(back_lbl, "Back");
  // lv_obj_add_event_cb(back_btn, bell_main_cb, LV_EVENT_CLICKED, lv_scr_act());
}

// Dựng khu vực To-Do vào đúng vị trí/kích thước của ui_Calendar2
static void create_home_todo_section_from_calendar() {
  // 1) Lấy parent + hình học của Calendar
  lv_obj_t *parent = lv_obj_get_parent(ui_Calendar2);
  lv_coord_t x = lv_obj_get_x(ui_Calendar2);
  lv_coord_t y = lv_obj_get_y(ui_Calendar2);
  lv_coord_t w = lv_obj_get_width(ui_Calendar2);
  lv_coord_t h = lv_obj_get_height(ui_Calendar2);

  // in xem thử
  Serial.printf("w=%d h=%d\n", (int)w, (int)h);

  // 2) Xoá Calendar
  lv_obj_del(ui_Calendar2);

  // 3) Viewport To-Do (có cuộn ngang)
  lv_obj_t *todo_area = lv_obj_create(parent);
  lv_obj_set_pos(todo_area, 250, 70);
  lv_obj_set_size(todo_area, w, h);
  lv_obj_set_style_pad_all(todo_area, 8, 0);
  lv_obj_set_style_pad_gap(todo_area, 8, 0);

  // Quan trọng: chỉ CUỘN NGANG cho toàn khung
  lv_obj_set_scroll_dir(todo_area, LV_DIR_HOR);
  lv_obj_set_scrollbar_mode(todo_area, LV_SCROLLBAR_MODE_AUTO);

  // 4) Nội dung bên trong (rộng hơn viewport để tạo scroll ngang)
  //    -> Đặt bề rộng > w (ví dụ 1.6x, tuỳ bạn)
  lv_coord_t content_w = w * 16 / 10;  // = 1.6 * w
  lv_obj_t *content = lv_obj_create(todo_area);
  // Làm phẳng style của content cho sạch
  lv_obj_remove_style_all(content);
  lv_obj_set_size(content, content_w, LV_SIZE_CONTENT);
  lv_obj_set_layout(content, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(content, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_all(content, 0, 0);
  lv_obj_set_style_pad_gap(content, 8, 0);

  // 4.1) Hàng nhập task (TextArea + Add) — rộng = 100% content_w
  lv_obj_t *row = lv_obj_create(content);
  lv_obj_remove_style_all(row);
  lv_obj_set_size(row, LV_PCT(100), 48);
  lv_obj_set_layout(row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(row, 8, 0);

  ta = lv_textarea_create(row);
  // Chừa 100px cho nút Add, dựa trên content_w
  lv_obj_set_size(ta, content_w - 100, 40);
  lv_textarea_set_placeholder_text(ta, "Add task");
  lv_textarea_set_one_line(ta, true);
  lv_textarea_set_cursor_click_pos(ta, true);
  lv_obj_add_event_cb(ta, ta_event_cb, LV_EVENT_ALL, NULL);

  btn_add = lv_btn_create(row);
  lv_obj_set_size(btn_add, 80, 40);
  lv_obj_t *lbl = lv_label_create(btn_add);
  lv_label_set_text(lbl, "Add");
  lv_obj_center(lbl);
  lv_obj_add_event_cb(btn_add, add_task_cb, LV_EVENT_CLICKED, NULL);

  // 4.2) Danh sách task — chỉ CUỘN DỌC
  list_cont = lv_obj_create(content);
  lv_obj_remove_style_all(list_cont);
  // Rộng full theo content_w; cao chiếm phần còn lại trong viewport h
  // Cách 1 (ổn định): set chiều cao cụ thể trừ đi chiều cao row + padding
  lv_obj_set_size(list_cont, LV_PCT(100), h - 48 - 8);  // 48: height row, 8: gap
  // Cách 2 (tuỳ chọn): dùng flex-grow để list_cont tự lấp đầy chiều cao
  // lv_obj_set_flex_grow(list_cont, 1);

  lv_obj_set_style_pad_all(list_cont, 6, 0);
  lv_obj_set_style_pad_gap(list_cont, 6, 0);
  lv_obj_set_layout(list_cont, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(list_cont, LV_FLEX_FLOW_COLUMN);

  // Quan trọng: chỉ CUỘN DỌC cho danh sách
  lv_obj_set_scroll_dir(list_cont, LV_DIR_VER);
  lv_obj_set_scrollbar_mode(list_cont, LV_SCROLLBAR_MODE_AUTO);

  // 3.3) Bàn phím cảm ứng (ẩn mặc định)
  kb = lv_keyboard_create(parent);
  lv_obj_set_size(kb, 480, 120);
  lv_obj_align(kb, LV_ALIGN_BOTTOM_MID, 0, 0);
  lv_keyboard_set_textarea(kb, ta);
  lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
}

// Tạo popup đổi tên
static void create_popup_ui() {
  lv_obj_t *scr = lv_scr_act();
  popup = lv_obj_create(scr);
  lv_obj_set_size(popup, 480, 250);
  lv_obj_align(popup, LV_ALIGN_CENTER, 0, 40);
  lv_obj_set_style_bg_color(popup, lv_palette_main(LV_PALETTE_LIGHT_BLUE), 0);
  lv_obj_add_flag(popup, LV_OBJ_FLAG_HIDDEN);

  edit_ta = lv_textarea_create(popup);
  lv_obj_set_size(edit_ta, 460, 40);
  lv_obj_align(edit_ta, LV_ALIGN_TOP_MID, 0, 10);
  lv_textarea_set_cursor_click_pos(edit_ta, true);
  lv_textarea_set_one_line(edit_ta, true);
  lv_obj_add_event_cb(edit_ta, ta_event_cb, LV_EVENT_ALL, NULL);

  edit_kb = lv_keyboard_create(popup);
  lv_obj_set_size(edit_kb, 460, 100);
  lv_obj_align(edit_kb, LV_ALIGN_TOP_MID, 0, 60);
  lv_keyboard_set_textarea(edit_kb, edit_ta);
  lv_obj_add_flag(edit_kb, LV_OBJ_FLAG_HIDDEN);

  save_btn = lv_btn_create(popup);
  lv_obj_set_size(save_btn, 80, 40);
  lv_obj_align(save_btn, LV_ALIGN_BOTTOM_LEFT, 10, -10);
  lv_obj_t *sb = lv_label_create(save_btn);
  lv_label_set_text(sb, "Save");
  lv_obj_add_event_cb(save_btn, save_popup_cb, LV_EVENT_CLICKED, NULL);

  cancel_btn = lv_btn_create(popup);
  lv_obj_set_size(cancel_btn, 80, 40);
  lv_obj_align(cancel_btn, LV_ALIGN_BOTTOM_RIGHT, -10, -10);
  lv_obj_t *cb = lv_label_create(cancel_btn);
  lv_label_set_text(cb, "Cancel");
  lv_obj_add_event_cb(cancel_btn, cancel_popup_cb, LV_EVENT_CLICKED, NULL);
}

// Tạo popup đặt ngày giờ
static void create_datetime_popup_ui() {
  lv_obj_t *scr = lv_scr_act();
  datetime_popup = lv_obj_create(scr);
  lv_obj_set_size(datetime_popup, 400, 300);
  lv_obj_align(datetime_popup, LV_ALIGN_CENTER, 0, 10);
  lv_obj_set_style_bg_color(datetime_popup, lv_palette_main(LV_PALETTE_LIGHT_GREEN), 0);
  lv_obj_add_flag(datetime_popup, LV_OBJ_FLAG_HIDDEN);

  lv_obj_t *date_roller = lv_roller_create(datetime_popup);
  lv_obj_set_size(date_roller, 180, 100);
  lv_obj_align(date_roller, LV_ALIGN_TOP_LEFT, 10, 10);
  lv_roller_set_options(date_roller,
                        "01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n30\n31", LV_ROLLER_MODE_NORMAL);
  lv_obj_set_user_data(date_roller, (void *)"day");
  lv_obj_set_style_text_align(date_roller, LV_TEXT_ALIGN_CENTER, 0);

  lv_obj_t *month_roller = lv_roller_create(datetime_popup);
  lv_obj_set_size(month_roller, 60, 100);
  lv_obj_align(month_roller, LV_ALIGN_TOP_LEFT, 200, 10);
  lv_roller_set_options(month_roller,
                        "01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12", LV_ROLLER_MODE_NORMAL);
  lv_obj_set_user_data(month_roller, (void *)"month");
  lv_obj_set_style_text_align(month_roller, LV_TEXT_ALIGN_CENTER, 0);

  lv_obj_t *year_roller = lv_roller_create(datetime_popup);
  lv_obj_set_size(year_roller, 80, 100);
  lv_obj_align(year_roller, LV_ALIGN_TOP_LEFT, 270, 10);
  lv_roller_set_options(year_roller,
                        "2020\n2021\n2022\n2023\n2024\n2025\n2026\n2027\n2028\n2029\n2030", LV_ROLLER_MODE_NORMAL);
  lv_obj_set_user_data(year_roller, (void *)"year");
  lv_obj_set_style_text_align(year_roller, LV_TEXT_ALIGN_CENTER, 0);

  lv_obj_t *time_roller = lv_roller_create(datetime_popup);
  lv_obj_set_size(time_roller, 80, 100);
  lv_obj_align(time_roller, LV_ALIGN_TOP_LEFT, 10, 120);
  lv_roller_set_options(time_roller,
                        "00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23", LV_ROLLER_MODE_NORMAL);
  lv_obj_set_user_data(time_roller, (void *)"hour");
  lv_obj_set_style_text_align(time_roller, LV_TEXT_ALIGN_CENTER, 0);

  lv_obj_t *min_roller = lv_roller_create(datetime_popup);
  lv_obj_set_size(min_roller, 80, 100);
  lv_obj_align(min_roller, LV_ALIGN_TOP_LEFT, 100, 120);
  lv_roller_set_options(min_roller,
                        "00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n30\n31\n32\n33\n34\n35\n36\n37\n38\n39\n40\n41\n42\n43\n44\n45\n46\n47\n48\n49\n50\n51\n52\n53\n54\n55\n56\n57\n58\n59", LV_ROLLER_MODE_NORMAL);
  lv_obj_set_user_data(min_roller, (void *)"min");
  lv_obj_set_style_text_align(min_roller, LV_TEXT_ALIGN_CENTER, 0);

  dt_confirm_btn = lv_btn_create(datetime_popup);
  lv_obj_set_size(dt_confirm_btn, 80, 40);
  lv_obj_align(dt_confirm_btn, LV_ALIGN_BOTTOM_LEFT, 10, 30);
  lv_obj_t *cf_lbl = lv_label_create(dt_confirm_btn);
  lv_label_set_text(cf_lbl, "Xác nhận");
  lv_obj_add_event_cb(dt_confirm_btn, dt_confirm_cb, LV_EVENT_CLICKED, NULL);

  dt_cancel_btn = lv_btn_create(datetime_popup);
  lv_obj_set_size(dt_cancel_btn, 80, 40);
  lv_obj_align(dt_cancel_btn, LV_ALIGN_BOTTOM_RIGHT, -10, 30);
  lv_obj_t *cn_lbl = lv_label_create(dt_cancel_btn);
  lv_label_set_text(cn_lbl, "Hủy");
  lv_obj_add_event_cb(dt_cancel_btn, dt_cancel_cb, LV_EVENT_CLICKED, NULL);
}



void pushTask(String title, String date = "01/01/2025", String time = "00:00") {
  FirebaseJson task;
  task.set("title", title.c_str());
  task.set("date", date.c_str());
  task.set("time", time.c_str());
  task.set("timestamp", (long long) millis());

  if (Firebase.RTDB.pushJSON(&fbdo, "/tasks", &task)) {
    Serial.println("✅ Task pushed: " + title);
  } else {
    Serial.println("❌ Push failed: " + fbdo.errorReason());
  }
}




// Thêm công việc mới
static void add_task_cb(lv_event_t *e) {
  const char *txt = lv_textarea_get_text(ta);
  if (txt && txt[0]) {
    pushTask(String(txt));   // sẽ auto thêm date/time ảo

    lv_obj_t *cont = lv_obj_create(list_cont);
    lv_obj_set_size(cont, 400, 40);
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_gap(cont, 5, LV_PART_MAIN);
    lv_obj_set_style_pad_all(cont, 5, LV_PART_MAIN);

    active_label = lv_label_create(cont);
    lv_label_set_text(active_label, txt);
    lv_obj_set_width(active_label, 180);
    lv_obj_align(active_label, LV_ALIGN_LEFT_MID, 0, 0);

    lv_obj_t *datetime_label = lv_label_create(cont);
    lv_label_set_text(datetime_label, "01/01/2025 00:00");
    lv_obj_set_width(datetime_label, 90);
    lv_obj_align(datetime_label, LV_ALIGN_LEFT_MID, 180, 0);

    lv_obj_t *pen_btn = lv_btn_create(cont);
    lv_obj_set_size(pen_btn, 30, 30);
    lv_obj_t *pen_lbl = lv_label_create(pen_btn);
    lv_label_set_text(pen_lbl, LV_SYMBOL_EDIT);
    lv_obj_align(pen_lbl, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(pen_btn, pencil_event_cb, LV_EVENT_CLICKED, active_label);

    lv_obj_t *bell_btn = lv_btn_create(cont);
    lv_obj_set_size(bell_btn, 30, 30);
    lv_obj_t *bell_lbl = lv_label_create(bell_btn);
    lv_label_set_text(bell_lbl, LV_SYMBOL_BELL);
    lv_obj_align(bell_lbl, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(bell_btn, bell_event_cb, LV_EVENT_CLICKED, cont);

    lv_obj_t *delete_btn = lv_btn_create(cont);
    lv_obj_set_size(delete_btn, 30, 30);
    lv_obj_t *delete_lbl = lv_label_create(delete_btn);
    lv_label_set_text(delete_lbl, LV_SYMBOL_TRASH);
    lv_obj_align(delete_lbl, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(delete_btn, delete_task_cb, LV_EVENT_CLICKED, cont);

    lv_textarea_set_text(ta, "");
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_align(list_cont, LV_ALIGN_CENTER, 0, 30);


    String date = "27/09/2025";
    String time = "21:20";

    save_tasks_to_eeprom();
    
  }
}

// Tạo 1 hàng task gọn gàng, đẹp
static lv_obj_t *create_task_row(const char *name_text, const char *dt_text) {
  lv_obj_t *cont = lv_obj_create(list_cont);
  lv_obj_remove_style_all(cont);
  lv_obj_set_size(cont, LV_PCT(100), 40);
  lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(cont,
                        LV_FLEX_ALIGN_START,   // main axis
                        LV_FLEX_ALIGN_CENTER,  // cross axis
                        LV_FLEX_ALIGN_CENTER   // track align
  );
  lv_obj_set_style_pad_all(cont, 5, 0);
  lv_obj_set_style_pad_gap(cont, 6, 0);

  // 1) Tên task (55%), cắt bớt bằng "..."
  lv_obj_t *name_label = lv_label_create(cont);
  lv_obj_set_width(name_label, LV_PCT(45));
  lv_label_set_long_mode(name_label, LV_LABEL_LONG_DOT);
  lv_label_set_text(name_label, name_text);

  // 2) Ngày giờ (25%)
  lv_obj_t *datetime_label = lv_label_create(cont);
  lv_obj_set_width(datetime_label, LV_PCT(25));
  lv_label_set_long_mode(datetime_label, LV_LABEL_LONG_CLIP);
  lv_label_set_text(datetime_label, dt_text);

  // 3) Spacer đẩy nút sang phải
  lv_obj_t *spacer = lv_obj_create(cont);
  lv_obj_remove_style_all(spacer);
  lv_obj_set_size(spacer, 0, 0);
  lv_obj_set_flex_grow(spacer, 1);

  // 4) Nút Edit
  lv_obj_t *pen_btn = lv_btn_create(cont);
  lv_obj_set_size(pen_btn, 30, 30);
  lv_obj_clear_flag(pen_btn, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t *pen_lbl = lv_label_create(pen_btn);
  lv_label_set_text(pen_lbl, LV_SYMBOL_EDIT);
  lv_obj_center(pen_lbl);
  // Lấy lại con trỏ label tên để callback sửa tên dùng đúng đối tượng
  lv_obj_add_event_cb(pen_btn, pencil_event_cb, LV_EVENT_CLICKED, name_label);

  // 5) (TUỲ CHỌN) Nút Chuông — nếu còn dùng hẹn giờ
  lv_obj_t *bell_btn = lv_btn_create(cont);
  lv_obj_set_size(bell_btn, 30, 30);
  lv_obj_clear_flag(bell_btn, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t *bell_lbl = lv_label_create(bell_btn);
  lv_label_set_text(bell_lbl, LV_SYMBOL_BELL);
  lv_obj_center(bell_lbl);
  lv_obj_add_event_cb(bell_btn, bell_event_cb, LV_EVENT_CLICKED, cont);

  // 6) Nút Xoá
  lv_obj_t *delete_btn = lv_btn_create(cont);
  lv_obj_set_size(delete_btn, 30, 30);
  lv_obj_clear_flag(delete_btn, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t *delete_lbl = lv_label_create(delete_btn);
  lv_label_set_text(delete_lbl, LV_SYMBOL_TRASH);
  lv_obj_center(delete_lbl);
  lv_obj_add_event_cb(delete_btn, delete_task_cb, LV_EVENT_CLICKED, cont);

  return cont;
}

// Xử lý nút bút chì
static void pencil_event_cb(lv_event_t *e) {
  active_label = (lv_obj_t *)lv_event_get_user_data(e);
  lv_textarea_set_text(edit_ta, lv_label_get_text(active_label));
  lv_obj_clear_flag(popup, LV_OBJ_FLAG_HIDDEN);
}

// Xử lý nút chuông trong danh sách công việc
static void bell_event_cb(lv_event_t *e) {
  lv_obj_t *cont = (lv_obj_t *)lv_event_get_user_data(e);
  lv_obj_t *datetime_label = lv_obj_get_child(cont, 1);
  const char *current_dt = lv_label_get_text(datetime_label);

  char day[3], month[3], year[5], hour[3], min[3];
  sscanf(current_dt, "%2s/%2s/%4s %2s:%2s", day, month, year, hour, min);

  for (int i = 0; i < lv_obj_get_child_cnt(datetime_popup); i++) {
    lv_obj_t *child = lv_obj_get_child(datetime_popup, i);
    if (lv_obj_check_type(child, &lv_roller_class)) {
      const char *type = (const char *)lv_obj_get_user_data(child);
      if (strcmp(type, "day") == 0) {
        lv_roller_set_selected(child, atoi(day) - 1, LV_ANIM_OFF);
      } else if (strcmp(type, "month") == 0) {
        lv_roller_set_selected(child, atoi(month) - 1, LV_ANIM_OFF);
      } else if (strcmp(type, "year") == 0) {
        lv_roller_set_selected(child, atoi(year) - 2020, LV_ANIM_OFF);
      } else if (strcmp(type, "hour") == 0) {
        lv_roller_set_selected(child, atoi(hour), LV_ANIM_OFF);
      } else if (strcmp(type, "min") == 0) {
        lv_roller_set_selected(child, atoi(min), LV_ANIM_OFF);
      }
    }
  }

  lv_obj_set_user_data(datetime_popup, cont);
  lv_obj_clear_flag(datetime_popup, LV_OBJ_FLAG_HIDDEN);
}

// Xóa công việc
static void delete_task_cb(lv_event_t *e) {
  lv_obj_t *cont = (lv_obj_t *)lv_event_get_user_data(e);
  lv_obj_del(cont);
  save_tasks_to_eeprom();
}

// Lưu tên mới
static void save_popup_cb(lv_event_t *e) {
  const char *newtxt = lv_textarea_get_text(edit_ta);
  if (newtxt && newtxt[0]) lv_label_set_text(active_label, newtxt);
  lv_obj_add_flag(popup, LV_OBJ_FLAG_HIDDEN);
  lv_obj_add_flag(edit_kb, LV_OBJ_FLAG_HIDDEN);
  save_tasks_to_eeprom();
}

// Hủy đổi tên
static void cancel_popup_cb(lv_event_t *e) {
  lv_obj_add_flag(popup, LV_OBJ_FLAG_HIDDEN);
  lv_obj_add_flag(edit_kb, LV_OBJ_FLAG_HIDDEN);
}

// Hiển thị/ẩn bàn phím
static void ta_event_cb(lv_event_t *e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t *target = lv_event_get_target(e);
  if (code == LV_EVENT_FOCUSED) {
    if (target == ta) {
      lv_keyboard_set_textarea(kb, ta);
      lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);
    } else if (target == edit_ta) {
      lv_keyboard_set_textarea(edit_kb, edit_ta);
      lv_obj_clear_flag(edit_kb, LV_OBJ_FLAG_HIDDEN);
    }
  } else if (code == LV_EVENT_DEFOCUSED) {
    if (target == ta) lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    else if (target == edit_ta) lv_obj_add_flag(edit_kb, LV_OBJ_FLAG_HIDDEN);
  }
}

// Xác nhận ngày giờ
static void dt_confirm_cb(lv_event_t *e) {
  lv_obj_t *cont = (lv_obj_t *)lv_obj_get_user_data(datetime_popup);
  lv_obj_t *datetime_label = lv_obj_get_child(cont, 1);

  char day[3], month[3], year[5], hour[3], min[3];
  for (int i = 0; i < lv_obj_get_child_cnt(datetime_popup); i++) {
    lv_obj_t *child = lv_obj_get_child(datetime_popup, i);
    if (lv_obj_check_type(child, &lv_roller_class)) {
      const char *type = (const char *)lv_obj_get_user_data(child);
      char buf[10];
      lv_roller_get_selected_str(child, buf, sizeof(buf));
      if (strcmp(type, "day") == 0) {
        strncpy(day, buf, sizeof(day));
      } else if (strcmp(type, "month") == 0) {
        strncpy(month, buf, sizeof(month));
      } else if (strcmp(type, "year") == 0) {
        strncpy(year, buf, sizeof(year));
      } else if (strcmp(type, "hour") == 0) {
        strncpy(hour, buf, sizeof(hour));
      } else if (strcmp(type, "min") == 0) {
        strncpy(min, buf, sizeof(min));
      }
    }
  }

  char new_datetime[MAX_DATETIME_LEN];
  snprintf(new_datetime, MAX_DATETIME_LEN, "%s/%s/%s %s:%s", day, month, year, hour, min);
  lv_label_set_text(datetime_label, new_datetime);
  lv_obj_add_flag(datetime_popup, LV_OBJ_FLAG_HIDDEN);
  save_tasks_to_eeprom();
}

// Hủy đặt ngày giờ
static void dt_cancel_cb(lv_event_t *e) {
  lv_obj_add_flag(datetime_popup, LV_OBJ_FLAG_HIDDEN);
}

// Lưu công việc vào EEPROM
static void save_tasks_to_eeprom() {
  for (int i = 0; i < EEPROM_SIZE; i++) EEPROM.write(i, 0);
  char task_buffer[EEPROM_SIZE] = { 0 };
  int offset = 0;
  int task_count = 0;

  for (uint32_t i = 0; i < lv_obj_get_child_cnt(list_cont); i++) {
    lv_obj_t *cont = lv_obj_get_child(list_cont, i);
    lv_obj_t *label = lv_obj_get_child(cont, 0);
    lv_obj_t *datetime_label = lv_obj_get_child(cont, 1);
    const char *txt = lv_label_get_text(label);
    const char *dt_txt = lv_label_get_text(datetime_label);

    if (offset + strlen(txt) + strlen(dt_txt) + 2 < EEPROM_SIZE && task_count < MAX_TASKS) {
      strcpy(task_buffer + offset, txt);
      offset += strlen(txt);
      task_buffer[offset++] = '|';
      strcpy(task_buffer + offset, dt_txt);
      offset += strlen(dt_txt);
      task_buffer[offset++] = '|';
      task_count++;
    } else {
      break;
    }
  }

  for (int i = 0; i < offset; i++) EEPROM.write(i, task_buffer[i]);
  EEPROM.commit();
}

// Tải công việc từ EEPROM
static void load_tasks_from_eeprom() {
  char task_buffer[EEPROM_SIZE] = { 0 };
  for (int i = 0; i < EEPROM_SIZE; i++) {
    task_buffer[i] = EEPROM.read(i);
    if (task_buffer[i] == 0) break;
  }

  char *token = strtok(task_buffer, "|");
  while (token != NULL && lv_obj_get_child_cnt(list_cont) < MAX_TASKS) {
    char task_name[MAX_TASK_LEN];
    strncpy(task_name, token, MAX_TASK_LEN - 1);
    task_name[MAX_TASK_LEN - 1] = '\0';

    token = strtok(NULL, "|");
    if (!token) break;
    char datetime_str[MAX_DATETIME_LEN];
    strncpy(datetime_str, token, MAX_DATETIME_LEN - 1);
    datetime_str[MAX_DATETIME_LEN - 1] = '\0';

    lv_obj_t *cont = lv_obj_create(list_cont);
    lv_obj_set_size(cont, 400, 40);
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_gap(cont, 5, LV_PART_MAIN);
    lv_obj_set_style_pad_all(cont, 5, LV_PART_MAIN);

    active_label = lv_label_create(cont);
    lv_label_set_text(active_label, task_name);
    lv_obj_set_width(active_label, 180);
    lv_obj_align(active_label, LV_ALIGN_LEFT_MID, 0, 0);

    lv_obj_t *datetime_label = lv_label_create(cont);
    lv_label_set_text(datetime_label, datetime_str);
    lv_obj_set_width(datetime_label, 90);
    lv_obj_align(datetime_label, LV_ALIGN_LEFT_MID, 180, 0);

    lv_obj_t *pen_btn = lv_btn_create(cont);
    lv_obj_set_size(pen_btn, 30, 30);
    lv_obj_t *pen_lbl = lv_label_create(pen_btn);
    lv_label_set_text(pen_lbl, LV_SYMBOL_EDIT);
    lv_obj_align(pen_lbl, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(pen_btn, pencil_event_cb, LV_EVENT_CLICKED, active_label);

    lv_obj_t *bell_btn = lv_btn_create(cont);
    lv_obj_set_size(bell_btn, 30, 30);
    lv_obj_t *bell_lbl = lv_label_create(bell_btn);
    lv_label_set_text(bell_lbl, LV_SYMBOL_BELL);
    lv_obj_align(bell_lbl, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(bell_btn, bell_event_cb, LV_EVENT_CLICKED, cont);

    lv_obj_t *delete_btn = lv_btn_create(cont);
    lv_obj_set_size(delete_btn, 30, 30);
    lv_obj_t *delete_lbl = lv_label_create(delete_btn);
    lv_label_set_text(delete_lbl, LV_SYMBOL_TRASH);
    lv_obj_align(delete_lbl, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(delete_btn, delete_task_cb, LV_EVENT_CLICKED, cont);

    token = strtok(NULL, "|");
  }
  lv_obj_align(list_cont, LV_ALIGN_CENTER, 0, 30);
}

// // Xử lý nút chuông trên màn hình chính
// static void bell_main_cb(lv_event_t *e) {
//     create_task_ui();
//     create_popup_ui();
//     create_datetime_popup_ui();
//     load_tasks_from_eeprom();
// }

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(3);
  uint16_t calData[5] = { 275, 3620, 264, 3532, 1 };
  tft.setTouch(calData);
  dht.begin();
  Wire.begin(38, 39);
  EEPROM.begin(EEPROM_SIZE);




  lv_init();
  buf = (lv_color_t *)malloc(DRAW_BUF_SIZE * sizeof(lv_color_t));
  if (buf == NULL) {
    Serial.println("Không thể cấp phát bộ nhớ cho bộ đệm vẽ!");
    while (1)
      ;
  }
  lv_disp_draw_buf_init(&draw_buf, buf, NULL, DRAW_BUF_SIZE);

#if LV_USE_LOG != 0
  lv_log_register_print_cb(my_print);
#endif

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = screenWidth;
  disp_drv.ver_res = screenHeight;
  disp_drv.flush_cb = my_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_drv_register(&disp_drv);

  static lv_indev_drv_t indev_drv;
  lv_indev_drv_init(&indev_drv);
  indev_drv.type = LV_INDEV_TYPE_POINTER;
  indev_drv.read_cb = my_touchpad_read;
  lv_indev_drv_register(&indev_drv);

  ui_init();
  connecting_To_WiFi();
  get_Data_from_OpenWeatherMap();
  get_DHT11_Sensor_Data();
  update_Weather_Data();

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  // Không dùng Auth → cho client ẩn danh
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("✅ Firebase signUp ok");
  } else {
    Serial.printf("❌ SignUp error: %s\n", config.signer.signupError.message.c_str());
  }

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);




// lv_obj_del(ui_Calendar2);
create_home_todo_section_from_calendar();
create_popup_ui();
load_tasks_from_eeprom();

if (!rtc.begin()) {
  Serial.println("Không tìm thấy RTC!");
  Serial.flush();
  while (1) delay(10);
}
if (!rtc.isrunning()) {
  Serial.println("RTC không chạy, đang đặt giờ!");
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

// // Thêm nút chuông vào màn hình chính
// lv_obj_t *bell_btn = lv_btn_create(lv_scr_act());
// lv_obj_set_size(bell_btn, 40, 40);
// lv_obj_align(bell_btn, LV_ALIGN_TOP_RIGHT, -60, 20);
// lv_obj_t *bell_lbl = lv_label_create(bell_btn);
// lv_label_set_text(bell_lbl, LV_SYMBOL_BELL);
// lv_obj_align(bell_lbl, LV_ALIGN_CENTER, 0, 0);
// lv_obj_add_event_cb(bell_btn, bell_main_cb, LV_EVENT_CLICKED, NULL);

Serial.println("Cài đặt hoàn tất");
}

void loop() {


  DateTime now = rtc.now();
  get_DateTime();
  update_UI();
  delay(5);
  delay(delayMS);
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    cnt++;
    if (cnt > INTERVAL_UPDATING_WEATHER_DATA) {
      cnt = 0;
      update_Weather_Data();
      update_Temperature_Humidity();
    }
  }
}