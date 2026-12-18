# جلسه ۲ — Extended FSM و مدیریت زمان

## متغیرهای حالت
| متغیر | نوع | کاربرد |
|---|---|---|
| smoke_level | عددی فرضی | نمونه دود |
| temperature_level | عددی فرضی | نمونه دما |
| confirmation_count | عدد صحیح | تعداد نمونه‌های غیرعادی متوالی |
| elapsed_ms | عدد صحیح | زمان سپری‌شده در حالت مشکوک |
| sensor_fault | بولی | نشانگر خطای ورودی |

## Guardها و Actionها
- G1: sensor_fault == false — اعتبار ورودی
- G2: confirmation_count >= 2 — تأیید چند نمونه متوالی
- G3: elapsed_ms >= confirmation_window_ms — پایان پنجره زمانی
- A1: ثبت رخداد در گزارش نرم‌افزاری
- A2: تغییر وضعیت منطقی شبیه‌ساز به ALARM

## نمودار توسعه‌یافته
    stateDiagram-v2
        [*] --> MONITORING
        MONITORING --> SUSPECTED: abnormal_sample / start_timer
        SUSPECTED --> ALARM: [count >= 2 && timer_done] / log_event
        SUSPECTED --> MONITORING: [normal_sample] / clear_counter
        MONITORING --> FAULT: [sensor_fault] / log_fault
        SUSPECTED --> FAULT: [sensor_fault] / log_fault

## شبه‌کد
    on_sample(sample):
        if sample.invalid:
            state = FAULT
        elif state == MONITORING and sample.abnormal:
            state = SUSPECTED
            confirmation_count = 1
            start_confirmation_timer()
        elif state == SUSPECTED:
            if sample.abnormal:
                confirmation_count += 1
            else:
                confirmation_count = 0
                state = MONITORING
        if state == SUSPECTED and confirmation_count >= 2 and timer_expired():
            state = ALARM
            log_event()

## تمرین
حداقل دو متغیر حالت، دو Guard و یک تایمر تعریف کنید. برای هر Guard یک مثال درست و نادرست بنویسید. تایمر فقط در مدل نرم‌افزاری استفاده می‌شود.

## معیار پذیرش
متغیرها تعریف روشن داشته باشند؛ Guardها آزمون‌پذیر باشند؛ مسیر خطا و پاک‌سازی شمارنده مشخص باشد.
