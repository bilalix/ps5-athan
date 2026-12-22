# Adhan 0.9.1

Prayer reminders for homebrew-enabled PS5 consoles. This beta uses PS5 notifications with a short sound. Check calculated times against your local timetable.

## Install

1. Extract the ZIP. Verify the files with `sha256sum -c SHA256SUMS` from this folder on Linux.
2. After your usual homebrew setup, with ShadowMount Plus and ELF Loader running, run **Adhan.elf** once through your payload manager. Adhan starts the service silently. Wait for the title scan before opening Media.
3. Open **Adhan** in Media, choose your city, check the times and select **Start reminders**. Try **Test notification**.
4. After homebrew starts, run the matching Adhan.elf again or open Adhan from Media. If your manager runs this ELF through Autoload, it starts the service without opening the browser. Adhan does not change your Autoload settings. Closing the page leaves reminders running. To stop them, go to **Change settings → Advanced settings → Stop Adhan**.

**Use a trusted local network only.** The dashboard is also available on port 18080 over unencrypted HTTP. Anyone who can reach it can see the saved location, change settings or stop reminders without a password. Do not expose it to the internet.

**Existing installation** — The installer refuses different files in the same title folder (PPSA97943). It cannot upgrade an earlier version automatically. If you see a conflict, keep the current installation and settings intact. Do not delete the folder to force installation.

## التثبيت

1. فك ضغط الملف وتحقّق من سلامة الملفات باستخدام SHA256SUMS.
2. بعد تشغيل بيئة الهومبرو وتفعيل ShadowMount Plus وELF Loader، شغّل Adhan.elf مرة واحدة من مدير الحمولات.
3. افتح تطبيق الأذان من قسم الوسائط، واختر مدينتك وراجع المواقيت مع التقويم المحلي، ثم ابدأ التذكيرات وجرّب الإشعار.
4. بعد تشغيل بيئة الهومبرو، شغّل Adhan.elf مجددًا أو افتح التطبيق من قسم الوسائط. إذا أضفت الملف إلى قائمة التشغيل التلقائي، تبدأ الخدمة دون فتح المتصفح. إغلاق الصفحة لا يوقف التذكيرات. يمكنك إيقافها من الإعدادات المتقدمة.

استخدم شبكة محلية موثوقة فقط. الاتصال غير مشفّر. يمكن لمن يصل إلى الصفحة على المنفذ 18080 الاطّلاع على الموقع المحفوظ وتغيير الإعدادات وإيقاف التذكيرات دون كلمة مرور. لا تُتِح الصفحة عبر الإنترنت.

لا يدعم المثبّت الترقية التلقائية. إذا ظهر تعارض، احتفظ بالتثبيت الحالي ولا تحذف مجلد التطبيق أو إعداداته.

## حول التطبيق والتراخيص

اختر «حول التطبيق والتراخيص» أسفل الصفحة. يمكنك مشاركة التطبيق وتعديله بموجب رخصة غنو العمومية، الإصدار الثالث أو أي إصدار لاحق. يُقدّم التطبيق دون ضمان في حدود ما يسمح به القانون. تجد نص الرخصة في LICENSE وإشعارات الجهات الأخرى في THIRD_PARTY_NOTICES.md.

## Source and terms

Select **About & Licences** at the bottom of the dashboard for the offline summary. The full terms and credits are included in this download. Adhan is independent homebrew with no affiliation to Sony Interactive Entertainment.

Adhan’s original software is licensed under GNU GPL version 3 or later, without warranty to the extent permitted by law. See LICENSE and THIRD_PARTY_NOTICES.md. Extract Adhan-0.9.1-source.tar.gz and read BUILD.md to rebuild or modify it.
