# PS5 Adhan

[العربية](#arabic) · [English](#try-it)

**[Download v0.9.1](https://github.com/bilalix/ps5-athan/releases/tag/v0.9.1)**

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

**Use the PS5 service only on a trusted local network.** Anyone who can reach the page can view the saved location, change settings or stop reminders without a password. Do not expose it to the internet. After homebrew setup, run the matching Adhan.elf to start reminders silently or open Adhan in Media. Payload Manager Autoload remains optional and unverified on hardware.

<a id="arabic"></a>
<div dir="rtl" lang="ar">

## أذان على بلايستيشن 5

**[تحميل الإصدار 0.9.1](https://github.com/bilalix/ps5-athan/releases/tag/v0.9.1)**

يذكّرك تطبيق **أذان** بمواقيت الصلوات الخمس بإشعار وصوت قصير أثناء اللعب. يحسب التطبيق المواقيت دون اتصال بالإنترنت، ويمكنك أيضًا ضبطها يدويًا. لا يشغّل التطبيق الأذان كاملًا حاليًا.

### البدء

1. بعد تشغيل بيئة التطبيقات المنزلية، تأكّد من تشغيل <bdi>ShadowMount Plus</bdi> ومحمّل ملفات <bdi>ELF</bdi>. شغّل ملف <bdi>Adhan.elf</bdi> مرة واحدة للتثبيت.
2. افتح **أذان** من قسم الوسائط، وابحث عن مدينتك واخترها. راجع المواقيت وقارنها بمواقيت مسجدك قبل اختيار **بدء التذكيرات**.
3. اختر **اختبار الإشعار** للتأكد من ظهور التنبيه وسماع صوته. اضغط على رمز الجرس بجانب أي صلاة لتفعيل تذكيرها أو إيقافه.
4. اضغط على الشمس لاختيار المظهر الفاتح، أو على الهلال للعودة إلى المظهر الداكن. يمكنك تغيير اللغة من أعلى الصفحة.

يمكنك إغلاق نافذة المتصفح ومتابعة اللعب. بعد تشغيل بيئة التطبيقات المنزلية، شغّل ملف <bdi>Adhan.elf</bdi> المطابق لبدء التذكيرات دون فتح المتصفح، أو افتح **أذان** من قسم الوسائط.

**استخدم التطبيق على شبكة محلية موثوقة فقط.** يمكن لأي شخص يصل إلى الصفحة الاطّلاع على الموقع المحفوظ وتغيير الإعدادات وإيقاف التذكيرات دون كلمة مرور. لا تُتِح الصفحة عبر الإنترنت.

[دليل التثبيت بالإنجليزية](docs/installation.md) · [الأجهزة والإصدارات التي اختبرناها](docs/compatibility.md) · [خريطة الطريق بالإنجليزية](docs/ROADMAP.md)

### الترخيص
اختر **حول التطبيق والتراخيص** أسفل الصفحة لعرض الإصدار والمصادر وملخص الرخصة. ستجد النصوص الكاملة في ملف الإصدار المضغوط.

يمكنك إعادة توزيع الشيفرة الأصلية لتطبيق أذان وتعديلها بموجب [رخصة غنو العمومية](LICENSE)، الإصدار الثالث أو أي إصدار لاحق تنشره مؤسسة البرمجيات الحرة، حسب اختيارك. تسري على المكتبات والبيانات التابعة لأطراف أخرى [شروط تراخيصها الخاصة](THIRD_PARTY_NOTICES.md).

</div>

## Licence
Select **About & Licences** at the bottom of the dashboard for the version, credits and licence summary. The full texts are in the release ZIP.

You may redistribute and modify Adhan’s original software under the [GNU General Public License](LICENSE), either version 3 or, at your option, any later version published by the Free Software Foundation (`GPL-3.0-or-later`). Adhan is provided without warranty, to the extent permitted by law.

Third-party code and data retain their own licences. See [third-party notices](THIRD_PARTY_NOTICES.md) and the [redistribution review](docs/REDISTRIBUTION.md).

## Project reference
See the [local release guide](docs/development.md#private-release-build) to prepare a ZIP with matching source, notices and checksums.

[Requirements](PROJECT_SPEC.md) · [Roadmap](docs/ROADMAP.md) · [Architecture](docs/architecture.md) · [Colour palette](docs/design/MIHRAB_PALETTE.md) · [Changes](CHANGELOG.md) · [Status](docs/STATUS.md) · [Decisions](docs/DECISIONS.md) · [Development log](docs/DEVELOPMENT_LOG.md) · [Third-party notices](THIRD_PARTY_NOTICES.md)
