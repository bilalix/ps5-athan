# PS5 Adhan

[العربية](#arabic) · [English](#try-it)

**[0.9.0-beta](CHANGELOG.md) · Unreleased**

Adhan is an offline prayer reminder app for homebrew-enabled PS5 consoles. Open Adhan from Media, choose your city and check the five prayer times. While you play, a PS5 notification and a short sound announce each enabled prayer.

![Arabic dashboard with sample times](docs/design/dashboard.png)

*Local preview with sample times. The dashboard supports Arabic, English and both light and dark modes in Mihrab.*

## Try it

- [Installation and first use](docs/installation.md) covers prerequisites, settings and stopping Adhan.
- [Compatibility](docs/compatibility.md) lists what has been tested and what remains open.
- [Development](docs/development.md) explains how to build the installer or try the dashboard without a console.

On Ubuntu 24.04 amd64 with Python 3, Git, Make, a C compiler and time zone data, run:

~~~sh
make test
make preview
~~~

Open http://127.0.0.1:8080/ for a local preview. Notifications are simulated. For a PS5 build, run `make setup` once, then `make package`. The output is `dist/Adhan.elf`. No build target contacts the console.

**Use the PS5 service only on a trusted local network.** Anyone who can reach its settings page can read and change settings. Start it manually after homebrew setup. Full Adhan audio and automatic startup remain future work.

<a id="arabic"></a>
<div dir="rtl" lang="ar">

## أذان على بلايستيشن 5

**النسخة التجريبية <bdi>0.9.0-beta</bdi> قيد التطوير ولم تُنشر بعد.**

يذكّرك تطبيق **أذان** بمواقيت الصلوات الخمس بإشعار وصوت قصير أثناء اللعب. يحسب التطبيق المواقيت دون اتصال بالإنترنت، ويمكنك أيضًا ضبطها يدويًا. لا يشغّل التطبيق الأذان كاملًا حاليًا.

### البدء

1. بعد تشغيل بيئة التطبيقات المنزلية، تأكّد من تشغيل <bdi>ShadowMount Plus</bdi> ومحمّل ملفات <bdi>ELF</bdi>. شغّل ملف <bdi>Adhan.elf</bdi> مرة واحدة للتثبيت.
2. افتح **أذان** من قسم الوسائط، وابحث عن مدينتك واخترها. راجع المواقيت وقارنها بمواقيت مسجدك قبل اختيار **بدء التذكيرات**.
3. اختر **اختبار الإشعار** للتأكد من ظهور التنبيه وسماع صوته. اضغط على رمز الجرس بجانب أي صلاة لتفعيل تذكيرها أو إيقافه.
4. اضغط على الشمس لاختيار المظهر الفاتح، أو على الهلال للعودة إلى المظهر الداكن. يمكنك تغيير اللغة من أعلى الصفحة.

يمكنك إغلاق نافذة المتصفح ومتابعة اللعب. بعد كل إعادة تشغيل للجهاز، شغّل بيئة التطبيقات المنزلية ثم افتح **أذان** من جديد.

**استخدم التطبيق على شبكة محلية موثوقة فقط.** يمكن لأي شخص يستطيع الوصول إلى صفحة الإعدادات الاطّلاع عليها وتعديلها.

[دليل التثبيت بالإنجليزية](docs/installation.md) · [الأجهزة والإصدارات التي اختبرناها](docs/compatibility.md) · [خريطة الطريق بالإنجليزية](docs/ROADMAP.md)

</div>

## Project reference

[Requirements](PROJECT_SPEC.md) · [Roadmap](docs/ROADMAP.md) · [Architecture](docs/architecture.md) · [Colour palette](docs/design/MIHRAB_PALETTE.md) · [Changes](CHANGELOG.md) · [Status](docs/STATUS.md) · [Decisions](docs/DECISIONS.md) · [Development log](docs/DEVELOPMENT_LOG.md) · [Third-party notices](THIRD_PARTY_NOTICES.md)
