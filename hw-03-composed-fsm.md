# جلسه ۳ — ترکیب ماشین‌های حالت

## ماشین‌های مستقل
1. Monitoring FSM: دریافت نمونه و تشخیص وضعیت منطقی.
2. Safety FSM: مدیریت وضعیت عادی، هشدار و خطای نرم‌افزاری.

## نمودار ترکیبی
    stateDiagram-v2
        state "Monitoring FSM" as M {
            [*] --> Sampling
            Sampling --> Evaluating: sample_ready
            Evaluating --> Sampling: normal
            Evaluating --> EventDetected: abnormal_confirmed
        }
        state "Safety FSM" as S {
            [*] --> Normal
            Normal --> Alert: alarm_event
            Normal --> Fault: sensor_error
            Alert --> Normal: test_reset
            Fault --> Normal: fault_cleared_in_test
        }
        M.EventDetected --> S.Alert: asynchronous event

## مفاهیم
- Synchronous: به‌روزرسانی دو ماشین در گام منطقی مشترک.
- Asynchronous: رخداد یک ماشین باعث تغییر مستقل ماشین دیگر می‌شود.
- Hierarchical FSM / Statecharts: حالت‌های تو‌در‌تو برای مدیریت پیچیدگی.
- Safety mode: در شبیه‌ساز، خطا باعث غیرفعال شدن خروجی‌های نرم‌افزاری می‌شود.

## تمرین
دو FSM مستقل طراحی کنید، پیام‌های بین آن‌ها را نام‌گذاری کنید و یک سناریوی خطا را در هر دو دنبال کنید.

## معیار پذیرش
مالکیت حالت‌ها، پیام‌های ارتباطی، مسیر خطا و بازنشانی روشن باشد.
