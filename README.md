# 🚀 STM32F103C8T6 - LED Blink bằng Timer Interrupt  

## 📌 Giới thiệu  
Dự án này minh họa cách sử dụng **Timer 2 (TIM2)** trên STM32F103C8T6 để tạo ngắt định kỳ.  
Mỗi lần Timer tràn, LED gắn tại chân **PC14** sẽ đổi trạng thái (bật ↔ tắt).  

---

## 🔧 Cấu hình phần cứng  
- **MCU**: STM32F103C8T6 (Blue Pill)  
- **LED**: nối vào chân **PC14** qua điện trở hạn dòng ~330Ω  
- **Nguồn**: 3.3V  

👉 Bạn có thể dùng LED on-board (nếu kit có LED tại PC13 hoặc PC14).  

---

## ⚙️ Nguyên lý hoạt động  
1. **Cấu hình GPIO**: PC14 là Output Push-Pull.  
2. **Cấu hình Timer 2**:  
   - **Prescaler (PSC) = 7199**  
   - **Auto-Reload Register (ARR) = 4999**  
   - Tần số Timer:  
     ```
     f_timer = 72 MHz / (PSC + 1) / (ARR + 1) 
             = 72,000,000 / 7200 / 5000 
             = 2 Hz
     ```
     ➝ Timer tràn sau **0.5 giây**.  
3. **Ngắt TIM2_IRQHandler**:  
   - Xóa cờ ngắt.  
   - Đổi trạng thái LED (toggle).  
4. Kết quả: LED nhấp nháy với chu kỳ **1 giây** (0.5s ON, 0.5s OFF).  

---

## 📚 Thư viện sử dụng  
- **Standard Peripheral Library (SPL)**: `stm32f10x.h`  

---

## ▶️ Hướng dẫn build & nạp  
1. Import code vào **Keil uVision** hoặc **STM32CubeIDE**.  
2. Biên dịch project.  
3. Nạp code qua **ST-LINK V2**.  
4. Quan sát LED tại chân **PC14** nhấp nháy.  

---
