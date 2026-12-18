# 🔥 EMBEDDED FIRE DETECTION & RESPONSE SYSTEM

<div align="center">

### سیستم کشف و اطفای حریق هوشمند
**Embedded & Real-Time Systems — Academic Project**

![Course](https://img.shields.io/badge/COURSE-Embedded%20%26%20Real--Time%20Systems-0891B2?style=for-the-badge)
![Project](https://img.shields.io/badge/PROJECT-Fire%20Detection-7C3AED?style=for-the-badge)
![Sessions](https://img.shields.io/badge/SESSIONS-01--12-2563EB?style=for-the-badge)

**پرهام اعتمادی‌نیا** · پروژه دانشگاهی

</div>

---

## 🧭 معرفی پروژه

این مخزن برای درس **سیستم‌های نهفته و بی‌درنگ** و بر اساس پروژهٔ «سیستم کشف و اطفای حریق هوشمند» تهیه شده است. محور کار، مدل‌سازی و شبیه‌سازی نرم‌افزاری پایش محیط، ارزیابی داده‌های فرضی حسگرها، تشخیص رخداد، مدیریت وضعیت، زمان‌بندی و ارتباطات نهفته است.

> **محدوده ایمنی و آموزشی:** این مخزن یک پروژه دانشگاهی و شبیه‌سازی نرم‌افزاری است. مدل‌ها و کدها برای اتصال یا کنترل تجهیزات واقعی اعلام و اطفای حریق، نصب حسگر، راه‌اندازی پمپ/شیر یا طراحی سامانه ایمنی عملیاتی ارائه نشده‌اند و جایگزین تجهیزات استاندارد و متخصصان ایمنی نیستند.

## 👨‍🎓 اطلاعات درس

| مشخصات | اطلاعات |
|---|---|
| **عنوان فارسی درس** | سیستم‌های نهفته و بی‌درنگ |
| **عنوان انگلیسی درس** | Embedded & Real-Time Systems |
| **موضوع پروژه** | سیستم کشف و اطفای حریق هوشمند |
| **استاد** | رسول‌زاده |
| **دانشجو** | پرهام اعتمادی‌نیا |

## 📚 منابع رسمی درس

- **[مشاهده سرفصل و برنامه جلسات استاد](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)** — مرجع اصلی ترتیب جلسات، تمرین‌های Git و عناوین امتحانی.
- **[مخزن درس سیستم‌های نهفته و بی‌درنگ](https://github.com/rasoulzadeh/rtes05q3-course)** — مخزن آموزشی استاد.

تمام تمرین‌های این مخزن با ترتیب و عنوان سرفصل بالا تطبیق داده شده‌اند. جلسه ۷ طبق برنامه استاد، آزمون میان‌ترم است و به‌جای تمرین مستقل، فایل راهنمای مرور دارد.

## 🎯 اهداف آموزشی

- مدل‌سازی سیستم گسسته و طراحی FSM و Extended FSM
- ترکیب ماشین‌های حالت و تعریف حالت‌های ایمنی نرم‌افزاری
- شناخت مفاهیم حسگر، عملگر و Memory-Mapped I/O
- بررسی معماری پردازنده و حافظه در سیستم‌های نهفته
- آشنایی با Interrupt، ISR، RTOS و Multitasking
- تحلیل زمان‌بندی RMS و EDF و مفاهیم WCET
- مقایسه پروتکل‌های I2C، SPI و CAN

## 🗂️ نقشه راه جلسات

| جلسه | موضوع | فایل تمرین |
|---:|---|---|
| 01 | مدل‌سازی سیستم گسسته و FSM | [hw-01-fsm.md](hw-01-fsm.md) |
| 02 | Extended FSM و مدیریت زمان | [hw-02-extended-fsm.md](hw-02-extended-fsm.md) |
| 03 | ترکیب ماشین‌های حالت | [hw-03-composed-fsm.md](hw-03-composed-fsm.md) |
| 04 | حسگرها، عملگرها و مبانی I/O | [hw-04-memory-map.md](hw-04-memory-map.md) |
| 05 | پردازنده نهفته و اجرای سطح پایین | [hw-05-main.c](hw-05-main.c) |
| 06 | معماری حافظه و بودجه حافظه | [hw-06-memory-budget.md](hw-06-memory-budget.md) |
| 07 | آزمون میان‌ترم و مرور مباحث | [hw-07-midterm-review.md](hw-07-midterm-review.md) |
| 08 | وقفه و روتین سرویس وقفه (ISR) | [hw-08-isr-pseudocode.c](hw-08-isr-pseudocode.c) |
| 09 | RTOS و چندوظیفگی | [hw-09-rtos-tasks.c](hw-09-rtos-tasks.c) |
| 10 | زمان‌بندی بی‌درنگ | [hw-10-real-time-scheduling.md](hw-10-real-time-scheduling.md) |
| 11 | تحلیل کمی، WCET و بهینه‌سازی | [hw-11-wcet-optimization.md](hw-11-wcet-optimization.md) · [کد بهینه‌شده](hw-11-optimized.c) |
| 12 | I2C / SPI / CAN و تحویل نهایی | [hw-12-communication-protocols.md](hw-12-communication-protocols.md) |

## 🧪 شبیه‌ساز نرم‌افزاری و آزمون‌ها

- [مدل شبیه‌سازی Python](src/fire_system.py)
- [آزمون‌های خودکار](tests/test_fire_system.py)
- [نمونه C جلسه ۱۱ برای بافر ثابت و اعتبارسنجی ورودی](hw-11-optimized.c)

اجرای آزمون‌ها از ریشه مخزن:

    python -m unittest discover -s tests -v

## 🧩 طراحی اولیه سامانه

مستند [fire_embedded_design.md](fire_embedded_design.md) شامل معرفی اولیه و نمودارهای مفهومی پروژه است. تمرین‌های دوازده جلسه، همین مدل اولیه را از دید ماشین حالت، I/O، پردازش، حافظه، زمان‌بندی و ارتباطات توسعه می‌دهند.

## 🧪 زبان‌ها و نوع پیاده‌سازی

- **C:** برای تمرین‌هایی که سرفصل استاد صراحتاً کد C یا شبه‌کد C خواسته است، مانند جلسه‌های ۵، ۸ و ۹.
- **Python:** برای شبیه‌سازی قابل‌اجرا و آزمون منطق نرم‌افزاری پروژه.
- **Markdown + Mermaid:** برای مستندات، جدول‌ها و نمودارهای معماری.

---

<div align="center">

**MODEL · SENSE · PROCESS · ANALYZE · DOCUMENT**

<sub>یک پروژه آموزشی برای پیوند مفاهیم سیستم‌های نهفته و بی‌درنگ</sub>

</div>
