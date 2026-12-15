#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifdef _WIN32
#include <windows.h>
#endif
#ifdef _WIN32
#include <shellapi.h>
#endif

#include <QApplication>
#include <QString>
#include <QFileInfo>
#include <QDir>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QStandardPaths>
#include <QWidget>
#include <QDialog>
#include <QFileDialog>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QListWidget>
#include <QAbstractItemModel>
#include <QMessageBox>
#include <QRegularExpression>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include <QKeyEvent>
#include <QScreen>
#include <QGuiApplication>
#include <QPalette>
#include <QStyleHints>
#include <QStyle>
#include <QDesktopServices>
#include <QUrl>
#include <QSettings>
#include <QTimer>
#include <QEvent>
#include <QList>
#include <QPair>
#include <algorithm>

struct PastelPalette {
    QString nameTh;
    QString nameEn;
    QString primary;
    QString primaryHover;
    QString secondary;
    QString accent;
    QString accentHover;
    // Light Mode
    QString lightBg;
    QString lightSurface;
    QString lightCard;
    QString lightInput;
    QString lightBorder;
    QString lightTab;
    QString lightBtn;
    QString lightBtnHover;
    QString lightPreview;
    // Dark Mode
    QString darkBg;
    QString darkSurface;
    QString darkCard;
    QString darkInput;
    QString darkBorder;
    QString darkTab;
    QString darkBtn;
    QString darkBtnHover;
    QString darkPreview;
};

inline const QList<PastelPalette>& getPastelPalettes() {
    static const QList<PastelPalette> list = {
        { // 0: ฟ้าพาสเทล
            "ฟ้าพาสเทล", "Sky Pastel",
            "#4A90D9", "#3B7EC4", "#7EC2F3", "#6488EA", "#5275D6",
            "#EEF5FC", "#FFFFFF", "#F7FBFF", "#F2F8FE", "#C6DCF0", "#DFECF9", "#E4EFFA", "#D3E4F6", "#DCE9F6",
            "#0F1722", "#16202F", "#1C293B", "#121A26", "#2B3D56", "#182334", "#213046", "#2B3E5A", "#0C121B"
        },
        { // 1: ชมพูซากุระ
            "ชมพูซากุระ", "Sakura Pink",
            "#D86C93", "#C45980", "#F3A3BE", "#B974C9", "#A45FB5",
            "#FCF1F5", "#FFFFFF", "#FFF8FA", "#FEF5F8", "#F1CAD8", "#F8DFE8", "#F7E4EC", "#F0D3DF", "#F5DCE5",
            "#1B1218", "#251821", "#2F202A", "#1E141B", "#483040", "#2A1C26", "#372431", "#462F3F", "#150E13"
        },
        { // 2: เขียวมิ้นต์
            "เขียวมิ้นต์", "Mint Matcha",
            "#3DA387", "#2F8E74", "#7CD4BC", "#4D9A9E", "#3D8589",
            "#EEF8F5", "#FFFFFF", "#F7FCFA", "#F2FAF7", "#C2E5DA", "#DBF1EA", "#E1F3ED", "#CFE9E0", "#D9EFE8",
            "#0F1B18", "#152521", "#1B2F2A", "#121F1C", "#2A463F", "#182A25", "#203731", "#2A4740", "#0B1513"
        },
        { // 3: ม่วงลาเวนเดอร์
            "ม่วงลาเวนเดอร์", "Lavender Mist",
            "#836ED6", "#6F5AC2", "#B5A5EE", "#9E77D9", "#8A63C6",
            "#F4F1FC", "#FFFFFF", "#FAF8FF", "#F6F3FE", "#D5CCF3", "#E8E1FA", "#ECE6FA", "#DDD4F5", "#E4DDF7",
            "#151221", "#1D192E", "#25203A", "#181526", "#393257", "#211C34", "#2C2645", "#383157", "#110E1B"
        },
        { // 4: ส้มพีช
            "ส้มพีช", "Warm Peach",
            "#DC8055", "#C86E44", "#F4B08E", "#D98A6C", "#C57759",
            "#FDF3EE", "#FFFFFF", "#FFF9F5", "#FEF6F1", "#F2D3C2", "#F9E5DA", "#F9EAE2", "#F2DACE", "#F6E2D7",
            "#1D1411", "#271C17", "#32241E", "#201713", "#4B362D", "#2C201A", "#3A2922", "#49352C", "#16100D"
        }
    };
    return list;
}

inline int getSavedThemePalette() {
    QSettings st("UniversalMediaDownloader", "AppAppearance");
    return std::clamp(st.value("paletteIdx", 0).toInt(), 0, static_cast<int>(getPastelPalettes().size()) - 1);
}

inline void setSavedThemePalette(int idx) {
    QSettings st("UniversalMediaDownloader", "AppAppearance");
    st.setValue("paletteIdx", std::clamp(idx, 0, static_cast<int>(getPastelPalettes().size()) - 1));
}

// 0 = Auto (ตาม Windows), 1 = Light (สว่าง), 2 = Dark (มืด)
inline int getSavedThemeMode() {
    QSettings st("UniversalMediaDownloader", "AppAppearance");
    return std::clamp(st.value("themeMode", 0).toInt(), 0, 2);
}

inline void setSavedThemeMode(int mode) {
    QSettings st("UniversalMediaDownloader", "AppAppearance");
    st.setValue("themeMode", std::clamp(mode, 0, 2));
}

inline bool isSystemDarkMode() {
    #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    return QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;
#else
    return QGuiApplication::palette().color(QPalette::Window).lightness() < 128;
#endif
}

inline bool isEffectiveDarkMode() {
    int m = getSavedThemeMode();
    if (m == 1) return false;
    if (m == 2) return true;
    return isSystemDarkMode();
}

inline void repolishWidget(QWidget *w) {
    if (!w || !w->style()) return;
    w->style()->unpolish(w);
    w->style()->polish(w);
    w->update();
}

// ปรับสีแถบ Title Bar ของ Windows 10/11 ให้ตรงกับโหมดสว่าง/มืดที่เลือก
inline void applyWindowsTitleBarTheme(QWidget *win, bool dark) {
#ifdef _WIN32
    if (!win) return;
    HWND hwnd = reinterpret_cast<HWND>(win->winId());
    if (!hwnd) return;
    HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
    if (!dwm) return;
    using DwmSetWindowAttributeFn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    auto fn = reinterpret_cast<DwmSetWindowAttributeFn>(GetProcAddress(dwm, "DwmSetWindowAttribute"));
    if (fn) {
        BOOL useDark = dark ? TRUE : FALSE;
        if (FAILED(fn(hwnd, 20, &useDark, sizeof(useDark)))) {
            fn(hwnd, 19, &useDark, sizeof(useDark));
        }
    }
    FreeLibrary(dwm);
#else
    Q_UNUSED(win);
    Q_UNUSED(dark);
#endif
}

inline void openFolderSafe(QWidget *parent, const QString &path, bool selectFile = false);

inline QString findLatestFileInDir(const QString &dirPath) {
    QDir dir(dirPath);
    if (!dir.exists()) return QString();
    QFileInfoList files = dir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot, QDir::Time);
    if (!files.isEmpty()) return files.first().absoluteFilePath();
    return QString();
}

inline QString resolveManagedYtDlp() {
#ifdef _WIN32
    QString localWin = QCoreApplication::applicationDirPath() + "/yt-dlp.exe";
    if (QFileInfo::exists(localWin)) return localWin;
    QString inPathWin = QStandardPaths::findExecutable("yt-dlp");
    return inPathWin.isEmpty() ? QString("yt-dlp") : inPathWin;
#else
    QString userDir = QDir::homePath() + "/.local/share/UniversalMediaDownloader/bin";
    QString userBin = userDir + "/yt-dlp";
    QFileInfo userFi(userBin);
    if (userFi.exists() && userFi.isFile() && userFi.size() > 0) {
        if (!userFi.isExecutable()) {
            QFile::setPermissions(userBin,
                QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner |
                QFile::ReadGroup | QFile::ExeGroup |
                QFile::ReadOther | QFile::ExeOther);
        }
        return userBin;
    }

    QStringList candidates = {
        QCoreApplication::applicationDirPath() + "/yt-dlp",
        "/opt/UniversalMediaDownloader/yt-dlp",
        "/usr/share/UniversalMediaDownloader/yt-dlp",
        QStandardPaths::findExecutable("yt-dlp")
    };

    for (const QString &src : candidates) {
        if (src.isEmpty()) continue;
        QFileInfo srcFi(src);
        if (!srcFi.exists() || !srcFi.isFile()) continue;

        if (QDir().mkpath(userDir)) {
            QFile::remove(userBin);
            QString realSrc = srcFi.canonicalFilePath().isEmpty()
                                  ? srcFi.absoluteFilePath()
                                  : srcFi.canonicalFilePath();
            if (QFile::copy(realSrc, userBin)) {
                QFile::setPermissions(userBin,
                    QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner |
                    QFile::ReadGroup | QFile::ExeGroup |
                    QFile::ReadOther | QFile::ExeOther);
                return userBin;
            }
        }
        return srcFi.absoluteFilePath();
    }
    return QString("yt-dlp");
#endif
}

class ModernAlertDialog : public QDialog {
public:
    enum Kind { Info, Warning, Error, Success };

    static void showAlert(QWidget *parent, const QString &title, const QString &text, Kind kind, const QString &openFolderPath = QString()) {
        QWidget *topWin = parent ? parent->window() : QApplication::activeWindow();

        // แผ่นฟิล์มหรี่แสงพื้นหลังหน้าต่างหลักให้กล่อง Alert เด่นขึ้น
        QWidget *backdrop = nullptr;
        if (topWin && topWin->isVisible()) {
            backdrop = new QWidget(topWin);
            backdrop->setGeometry(topWin->rect());
            backdrop->setStyleSheet("background-color: rgba(15, 23, 42, 115);");
            backdrop->show();
            backdrop->raise();
        }

        ModernAlertDialog dlg(topWin, title, text, kind, openFolderPath);
        if (topWin && topWin->isVisible()) {
            QPoint center = topWin->mapToGlobal(topWin->rect().center());
            dlg.adjustSize();
            dlg.move(center.x() - dlg.width() / 2, center.y() - dlg.height() / 2);
        }
        dlg.exec();

        if (backdrop) {
            backdrop->hide();
            backdrop->deleteLater();
        }
    }

protected:
    void keyPressEvent(QKeyEvent *ev) override {
        if (ev->key() == Qt::Key_Escape || ev->key() == Qt::Key_Return || ev->key() == Qt::Key_Enter) {
            accept();
            return;
        }
        QDialog::keyPressEvent(ev);
    }

private:
    ModernAlertDialog(QWidget *parent, const QString &title, const QString &text, Kind kind, const QString &openFolderPath = QString())
        : QDialog(parent) {
        setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        setAttribute(Qt::WA_TranslucentBackground);
        setModal(true);
        setProperty("isModernAlert", true);

        bool dark = isEffectiveDarkMode();
        const PastelPalette &pal = getPastelPalettes()[getSavedThemePalette()];

        // ตรวจจับข้อความสำเร็จอัตโนมัติ (เช่น "สำเร็จ", "Success", "เสร็จสมบูรณ์") เพื่อเปลี่ยนไอคอนเป็น ✓ สีเขียว
        QString combined = (title + " " + text).toLower();
        if (kind == Info && (combined.contains("สำเร็จ") || combined.contains("success") ||
                             combined.contains("เสร็จสมบูรณ์") || combined.contains("completed") ||
                             combined.contains("เรียบร้อย"))) {
            kind = Success;
        }

        // ใช้สีจากธีมพาสเทลที่เลือกอยู่ทั้งโหมดสว่างและโหมดมืด
        QString iconChar = "i";
        QString iconBg   = dark ? pal.darkBtn     : pal.lightTab;
        QString iconFg   = pal.primary;
        QString btnBg    = pal.primary;
        QString btnHover = pal.primaryHover;

        if (kind == Success) {
            iconChar = "✓";
            iconFg   = pal.primary;
            btnBg    = pal.primary;
            btnHover = pal.primaryHover;
        } else if (kind == Warning) {
            iconChar = "!";
            iconFg   = pal.accent;
            btnBg    = pal.accent;
            btnHover = pal.accentHover;
        } else if (kind == Error) {
            iconChar = "✕";
            iconFg   = "#E05A5A";
            btnBg    = "#E05A5A";
            btnHover = "#C94646";
        }

        QString cardBg   = dark ? pal.darkCard    : pal.lightCard;
        QString border   = dark ? pal.primary     : pal.lightBorder;
        QString titleCol = dark ? "#F1F5F9"       : "#1E293B";
        QString bodyCol  = dark ? "#94A3B8"       : "#64748B";

        auto *outer = new QVBoxLayout(this);
        outer->setContentsMargins(18, 18, 18, 18);

        auto *card = new QFrame(this);
        card->setMinimumWidth(360);
        card->setMaximumWidth(460);
        card->setStyleSheet(QString(
            "QFrame { background-color: %1; border: 1.5px solid %2; border-radius: 18px; }")
            .arg(cardBg, border));

        auto *shadow = new QGraphicsDropShadowEffect(card);
        shadow->setBlurRadius(32);
        shadow->setOffset(0, 10);
        shadow->setColor(QColor(0, 0, 0, dark ? 150 : 55));
        card->setGraphicsEffect(shadow);

        auto *lay = new QVBoxLayout(card);
        lay->setContentsMargins(26, 26, 26, 22);
        lay->setSpacing(12);

        // วงกลมไอคอนใหญ่ด้านบน
        auto *iconLbl = new QLabel(iconChar, card);
        iconLbl->setFixedSize(62, 62);
        iconLbl->setAlignment(Qt::AlignCenter);
        iconLbl->setStyleSheet(QString(
            "background-color: %1; color: %2; border: 2px solid %2; "
            "border-radius: 31px; font-size: 28px; font-weight: 800;")
            .arg(iconBg, iconFg));
        lay->addWidget(iconLbl, 0, Qt::AlignHCenter);

        // หัวข้อ Alert
        auto *titleLbl = new QLabel(title, card);
        titleLbl->setAlignment(Qt::AlignCenter);
        titleLbl->setWordWrap(true);
        titleLbl->setStyleSheet(QString(
            "background: transparent; border: none; color: %1; font-size: 17px; font-weight: 700;")
            .arg(titleCol));
        lay->addWidget(titleLbl);

        // รายละเอียดข้อความ (เลือกคัดลอกข้อความได้ด้วยเมาส์)
        auto *msgLbl = new QLabel(text, card);
        msgLbl->setAlignment(Qt::AlignCenter);
        msgLbl->setWordWrap(true);
        msgLbl->setTextInteractionFlags(Qt::TextSelectableByMouse);
        msgLbl->setStyleSheet(QString(
            "background: transparent; border: none; color: %1; font-size: 13.5px; line-height: 1.4;")
            .arg(bodyCol));
        lay->addWidget(msgLbl);

        lay->addSpacing(6);

        // แถวปุ่มด้านล่าง (มีปุ่มเปิดโฟลเดอร์ดาวน์โหลดเมื่อส่ง openFolderPath เข้ามา)
        bool looksThai = (title + text).contains(QRegularExpression("[\\x{0E00}-\\x{0E7F}]"));
        auto *btnRow = new QHBoxLayout();
        btnRow->setSpacing(10);
        btnRow->addStretch();

        if (!openFolderPath.trimmed().isEmpty()) {
            auto *openBtn = new QPushButton(looksThai ? "เปิดโฟลเดอร์ดาวน์โหลด" : "Open Download Folder", card);
            openBtn->setCursor(Qt::PointingHandCursor);
            openBtn->setMinimumHeight(38);
            openBtn->setStyleSheet(QString(
                "QPushButton { background-color: %1; color: %2; border: 1.5px solid %3; "
                "border-radius: 10px; font-size: 13px; font-weight: 700; padding: 8px 18px; }"
                "QPushButton:hover { background-color: %4; }")
                .arg(dark ? pal.darkBtn : pal.lightBtn, titleCol, border, dark ? pal.darkBtnHover : pal.lightBtnHover));
            connect(openBtn, &QPushButton::clicked, this, [this, parent, openFolderPath]() {
                QFileInfo fi(openFolderPath.trimmed());
                QString target = fi.isFile() ? fi.absoluteFilePath() : findLatestFileInDir(openFolderPath.trimmed());
                if (!target.isEmpty()) {
                    openFolderSafe(parent, target, true);
                } else {
                    openFolderSafe(parent, openFolderPath.trimmed(), false);
                }
                accept();
            });
            btnRow->addWidget(openBtn);
        }

        auto *okBtn = new QPushButton(looksThai ? "ตกลง" : "OK", card);
        okBtn->setCursor(Qt::PointingHandCursor);
        okBtn->setMinimumHeight(38);
        okBtn->setMinimumWidth(110);
        okBtn->setStyleSheet(QString(
            "QPushButton { background-color: %1; color: #FFFFFF; border: none; "
            "border-radius: 10px; font-size: 13.5px; font-weight: 700; padding: 8px 24px; }"
            "QPushButton:hover { background-color: %2; }")
            .arg(btnBg, btnHover));
        connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
        btnRow->addWidget(okBtn);
        btnRow->addStretch();
        lay->addLayout(btnRow);

        outer->addWidget(card);

        // แอนิเมชันเฟดอินนุ่มๆ ตอนเปิด
        setWindowOpacity(0.0);
        auto *anim = new QPropertyAnimation(this, "windowOpacity", this);
        anim->setDuration(140);
        anim->setStartValue(0.0);
        anim->setEndValue(1.0);
        anim->start(QAbstractAnimation::DeleteWhenStopped);
    }
};

namespace ModernAlertBridge {
    inline QMessageBox::StandardButton information(QWidget *parent, const QString &title, const QString &text,
                                                   QMessageBox::StandardButtons = QMessageBox::Ok,
                                                   QMessageBox::StandardButton = QMessageBox::NoButton) {
        ModernAlertDialog::showAlert(parent, title, text, ModernAlertDialog::Info);
        return QMessageBox::Ok;
    }
    inline QMessageBox::StandardButton warning(QWidget *parent, const QString &title, const QString &text,
                                               QMessageBox::StandardButtons = QMessageBox::Ok,
                                               QMessageBox::StandardButton = QMessageBox::NoButton) {
        ModernAlertDialog::showAlert(parent, title, text, ModernAlertDialog::Warning);
        return QMessageBox::Ok;
    }
    inline QMessageBox::StandardButton critical(QWidget *parent, const QString &title, const QString &text,
                                                QMessageBox::StandardButtons = QMessageBox::Ok,
                                                QMessageBox::StandardButton = QMessageBox::NoButton) {
        ModernAlertDialog::showAlert(parent, title, text, ModernAlertDialog::Error);
        return QMessageBox::Ok;
    }
}

inline void openFolderSafe(QWidget *parent, const QString &path, bool selectFile) {
    QString cleanPath = path.trimmed();
    if (cleanPath.isEmpty()) return;
    QFileInfo fi(cleanPath);
    if (!fi.exists()) {
        ModernAlertBridge::warning(parent, "ไม่พบโฟลเดอร์", "ไม่พบตำแหน่งไฟล์หรือโฟลเดอร์:\n" + cleanPath);
        return;
    }
#ifdef _WIN32
    QString nativePath = QDir::toNativeSeparators(fi.absoluteFilePath());
    if (selectFile && fi.isFile()) {
        QString params = QString("/select,\"%1\"").arg(nativePath);
        ShellExecuteW(nullptr, L"open", L"explorer.exe",
                      reinterpret_cast<LPCWSTR>(params.utf16()), nullptr, SW_SHOWNORMAL);
    } else {
        QString dirPath = fi.isDir() ? nativePath : QDir::toNativeSeparators(fi.absolutePath());
        ShellExecuteW(nullptr, L"open", reinterpret_cast<LPCWSTR>(dirPath.utf16()),
                      nullptr, nullptr, SW_SHOWNORMAL);
    }
#else
    bool highlight = (selectFile && fi.isFile());
    QString targetPath = highlight ? fi.absoluteFilePath()
                                   : (fi.isDir() ? fi.absoluteFilePath() : fi.absolutePath());
    QString dirPath = fi.isDir() ? fi.absoluteFilePath() : fi.absolutePath();
    QString uriStr = QString::fromUtf8(QUrl::fromLocalFile(targetPath).toEncoded());
    uriStr.replace("'", "%27").replace("\"", "%22");

    QString method = highlight ? "org.freedesktop.FileManager1.ShowItems"
                               : "org.freedesktop.FileManager1.ShowFolders";

    // ล้าง XDG_ACTIVATION_TOKEN และ DESKTOP_STARTUP_ID เพื่อแก้ปัญหาเคอร์เซอร์หมุนโหลดค้างบน Ubuntu GNOME
    // และเรียก D-Bus FileManager1 พร้อม fallback อัตโนมัติไป gio open / xdg-open
    QString script =
        "unset DESKTOP_STARTUP_ID XDG_ACTIVATION_TOKEN QT_QPA_PLATFORM QT_PLUGIN_PATH QML2_IMPORT_PATH; "
        "gdbus call --session --dest org.freedesktop.FileManager1 "
        "--object-path /org/freedesktop/FileManager1 "
        "--method \"$1\" \"['$2']\" \"\" >/dev/null 2>&1 "
        "|| gio open \"$3\" >/dev/null 2>&1 "
        "|| xdg-open \"$3\" >/dev/null 2>&1";

    QProcess proc;
    proc.setProgram("/bin/sh");
    proc.setArguments({"-c", script, "sh", method, uriStr, dirPath});
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.remove("DESKTOP_STARTUP_ID");
    env.remove("XDG_ACTIVATION_TOKEN");
    proc.setProcessEnvironment(env);
    proc.setStandardInputFile(QProcess::nullDevice());
    proc.setStandardOutputFile(QProcess::nullDevice());
    proc.setStandardErrorFile(QProcess::nullDevice());
    if (!proc.startDetached()) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(dirPath));
    }
#endif
}

inline void translateTab1Widgets(QWidget *root, bool toThai) {
    if (!root) return;
    static const QList<QPair<QString, QString>> dict = {
        {"ค้นหาวิดีโอ YouTube หรือวางลิงก์ (YouTube / Facebook / TikTok / เว็บภายนอก):", "Search YouTube or paste URL (YouTube / Facebook / TikTok / Web):"},
        {"รายการวิดีโอที่พบ (คลิกเพื่อเลือก หรือกดปุ่ม 'เริ่มดาวน์โหลด'):", "Search Results (click to select, then press 'Start Download'):"},
        {"รูปแบบไฟล์:", "Format:"},
        {"ความละเอียด / คุณภาพ:", "Resolution / Quality:"},
        {"สิทธิ์เบราว์เซอร์ (สำหรับเว็บ/FB ที่ต้องล็อกอิน):", "Browser Cookies (for private/login sites):"},
        {"ตำแหน่งที่บันทึกไฟล์:", "Save Location:"},
        {"ค้นหา", "Search"},
        {"เลือกโฟลเดอร์...", "Browse..."},
        {"ยกเลิก", "Cancel"},
        {"เริ่มดาวน์โหลด", "Start Download"},
        {"พร้อมใช้งาน — พิมพ์คำค้นหาหรือวางลิงก์ได้เลย", "Ready — Type keywords or paste a link"},
        {"ดาวน์โหลดและบันทึกไฟล์เสร็จสมบูรณ์!", "Download completed successfully!"},
        {"MP4 (วิดีโอพร้อมเสียง)", "MP4 (Video + Audio)"},
        {"MP3 (เฉพาะเสียง)", "MP3 (Audio Only)"},
        {"สูงสุดอัตโนมัติ (Best Available)", "Best Available (Auto)"},
        {"ไม่ต้องใช้ (คลิปสาธารณะทั่วไป)", "None (Public Videos)"},
        {"พิมพ์คำค้นหา หรือวางลิงก์วิดีโอจาก YouTube, Facebook, TikTok, X, Instagram, เว็บทั่วไป...", "Type search keywords or paste URL from YouTube, Facebook, TikTok, X, Instagram, Web..."}
    };

    auto mapText = [&](const QString &src) -> QString {
        for (const auto &kv : dict) {
            if (toThai && src == kv.second) return kv.first;
            if (!toThai && src == kv.first) return kv.second;
        }
        return src;
    };

    for (QLabel *w : root->findChildren<QLabel*>()) w->setText(mapText(w->text()));
    for (QPushButton *w : root->findChildren<QPushButton*>()) w->setText(mapText(w->text()));
    for (QLineEdit *le : root->findChildren<QLineEdit*>()) {
        if (!le->placeholderText().isEmpty()) le->setPlaceholderText(mapText(le->placeholderText()));
    }
    for (QComboBox *cb : root->findChildren<QComboBox*>()) {
        for (int i = 0; i < cb->count(); ++i) cb->setItemText(i, mapText(cb->itemText(i)));
    }
}

// ล้างสีตัวหนังสือสีขาว/พื้นหลังดำที่ฝังในรายการผลค้นหา YouTube (QListWidget)
inline void cleanListWidgetItems(QListWidget *list) {
    if (!list) return;
    for (int i = 0; i < list->count(); ++i) {
        QWidget *iw = list->itemWidget(list->item(i));
        if (!iw) continue;
        iw->setStyleSheet("background: transparent;");
        for (QLabel *lbl : iw->findChildren<QLabel*>()) {
            if (!lbl->pixmap().isNull()) continue;
            QString ss = lbl->styleSheet().toLower();
            if (ss.contains("#8") || ss.contains("#9") || ss.contains("#a") || ss.contains("#b") || ss.contains("gray") || ss.contains("11px") || ss.contains("12px")) {
                lbl->setProperty("muted", true);
            } else {
                lbl->setProperty("section", true);
            }
            lbl->setStyleSheet("background: transparent;");
            repolishWidget(lbl);
        }
    }
}

// ล้างสไตล์สีดำแบบตายตัวของฟอร์มทั้งหมดในหน้าดาวน์โหลดหลัก
inline void clearTab1HardcodedStyles(QWidget *root) {
    if (!root) return;
    if (!root->styleSheet().isEmpty()) root->setStyleSheet("");

    for (QWidget *w : root->findChildren<QWidget*>()) {
        if (auto *btn = qobject_cast<QPushButton*>(w)) {
            QString t = btn->text();
            if (t.contains("เริ่มดาวน์โหลด") || t.contains("Start Download")) {
                btn->setProperty("primary", true);
            } else if (t.contains("ค้นหา") || t.contains("Search")) {
                btn->setProperty("accent", true);
            } else if (t.contains("ยกเลิก") || t.contains("Cancel")) {
                btn->setProperty("danger", true);
            }
            if (!btn->styleSheet().isEmpty()) btn->setStyleSheet("");
            repolishWidget(btn);
        } else if (auto *lbl = qobject_cast<QLabel*>(w)) {
            if (lbl->text().contains("Universal Media Downloader")) {
                lbl->setProperty("appTitle", true);
            }
            if (lbl->pixmap().isNull() && !lbl->styleSheet().isEmpty()) {
                lbl->setStyleSheet("");
            }
            repolishWidget(lbl);
        } else if (auto *list = qobject_cast<QListWidget*>(w)) {
            if (!list->styleSheet().isEmpty()) list->setStyleSheet("");
            repolishWidget(list);
            cleanListWidgetItems(list);
            if (!list->property("umdListHooked").toBool() && list->model()) {
                list->setProperty("umdListHooked", true);
                QObject::connect(list->model(), &QAbstractItemModel::rowsInserted, list, [list]() {
                    QTimer::singleShot(0, list, [list]() { cleanListWidgetItems(list); });
                });
            }
        } else {
            if (!w->styleSheet().isEmpty()) {
                w->setStyleSheet("");
                repolishWidget(w);
            }
        }
    }
}

// ปรับธีมหน้าต่างแจ้งเตือน (เช่น PremiumDialog) ให้เปลี่ยนตามโหมดสว่าง/มืดด้วย
inline void styleCustomDialog(QDialog *dlg) {
    if (!dlg || dlg->property("umdInStylePass").toBool()) return;
    dlg->setProperty("umdInStylePass", true);

    if (!dlg->styleSheet().isEmpty()) dlg->setStyleSheet("");
    for (QWidget *w : dlg->findChildren<QWidget*>()) {
        if (auto *lbl = qobject_cast<QLabel*>(w)) {
            QString ss = lbl->styleSheet().toLower();
            if (ss.contains("border-radius")) continue; // คงไอคอนวงกลมสี (! / ✓ / ✕) ไว้
            if (ss.contains("bold") || ss.contains("700") || ss.contains("600") || ss.contains("16px") || ss.contains("17px") || ss.contains("18px")) {
                lbl->setProperty("section", true);
            } else {
                lbl->setProperty("muted", true);
            }
            lbl->setStyleSheet("");
            repolishWidget(lbl);
        } else if (auto *btn = qobject_cast<QPushButton*>(w)) {
            QString ss = btn->styleSheet().toLower();
            if (ss.contains("#1") || ss.contains("#2") || ss.contains("#3")) {
                btn->setStyleSheet("");
                repolishWidget(btn);
            }
        } else if (auto *frm = qobject_cast<QFrame*>(w)) {
            if (!frm->styleSheet().isEmpty()) {
                frm->setStyleSheet("");
                repolishWidget(frm);
            }
        }
    }
    repolishWidget(dlg);
    dlg->setProperty("umdInStylePass", false);
}

class AppThemeEnforcer : public QObject {
public:
    explicit AppThemeEnforcer(QObject *parent = nullptr) : QObject(parent) {}

protected:
    bool eventFilter(QObject *obj, QEvent *ev) override {
        if (ev->type() == QEvent::Show) {
            if (auto *dlg = qobject_cast<QDialog*>(obj)) {
                if (dlg->property("isModernAlert").toBool() ||
                    dlg->property("skipModernAlert").toBool() ||
                    qobject_cast<QFileDialog*>(dlg)) {
                    return QObject::eventFilter(obj, ev);
                }

                // ดักจับ Alert เก่าในหน้า 1 (PremiumDialog) แล้วส่งต่อให้ ModernAlertDialog แสดงแทน
                if (!dlg->property("umdRedirected").toBool()) {
                    dlg->setProperty("umdRedirected", true);
                    QString title = dlg->windowTitle().trimmed();
                    QStringList bodyLines;
                    ModernAlertDialog::Kind kind = ModernAlertDialog::Info;

                    for (QLabel *lbl : dlg->findChildren<QLabel*>()) {
                        QString t = lbl->text().trimmed();
                        if (t.isEmpty()) continue;
                        QString ss = lbl->styleSheet().toLower();

                        if (t == "!" || ss.contains("#f59e0b") || ss.contains("#f97316") || ss.contains("orange")) {
                            kind = ModernAlertDialog::Warning;
                            if (t.length() <= 2) continue;
                        } else if (t == "✕" || t == "X" || ss.contains("#ef4444") || ss.contains("#dc2626")) {
                            kind = ModernAlertDialog::Error;
                            if (t.length() <= 2) continue;
                        } else if (t == "✓" || ss.contains("#10b981") || ss.contains("#22c55e")) {
                            kind = ModernAlertDialog::Success;
                            if (t.length() <= 2) continue;
                        }

                        if (title.isEmpty()) {
                            title = t;
                        } else if (t != title) {
                            bodyLines << t;
                        }
                    }

                    QString body = bodyLines.join("\n");
                    if (body.isEmpty()) body = title;
                    QWidget *parentWin = dlg->parentWidget();

                    dlg->setWindowOpacity(0.0);
                    QTimer::singleShot(0, dlg, [dlg, parentWin, title, body, kind]() {
                        dlg->accept();
                        ModernAlertDialog::showAlert(parentWin, title, body, kind);
                    });
                    return true;
                }
            }
        }
        return QObject::eventFilter(obj, ev);
    }
};

inline QString getModernThemeStyle(bool dark, int paletteIdx = -1) {
    const auto &palettes = getPastelPalettes();
    int idx = (paletteIdx < 0) ? getSavedThemePalette() : std::clamp(paletteIdx, 0, static_cast<int>(palettes.size()) - 1);
    const PastelPalette &p = palettes[idx];

    QString bg        = dark ? p.darkBg      : p.lightBg;
    QString surface   = dark ? p.darkSurface : p.lightSurface;
    QString card      = dark ? p.darkCard    : p.lightCard;
    QString inputBg   = dark ? p.darkInput   : p.lightInput;
    QString border    = dark ? p.darkBorder  : p.lightBorder;
    QString text      = dark ? "#F1F5F9"     : "#1E293B";
    QString muted     = dark ? "#94A3B8"     : "#64748B";
    QString btnBg     = dark ? p.darkBtn     : p.lightBtn;
    QString btnHover  = dark ? p.darkBtnHover: p.lightBtnHover;
    QString tabBg     = dark ? p.darkTab     : p.lightTab;
    QString previewBg = dark ? p.darkPreview : p.lightPreview;

    QString css = R"(
        QMainWindow, QWidget {
            background-color: {{BG}};
            color: {{TEXT}};
            font-family: 'Segoe UI', 'Leelawadee UI', sans-serif;
            font-size: 13px;
        }
        QDialog {
            background-color: {{SURFACE}};
            color: {{TEXT}};
        }
        QLabel, QCheckBox {
            background-color: transparent;
        }
        QLabel[preview="true"] {
            background-color: {{PREVIEW_BG}};
            border: 1px solid {{BORDER}};
            border-radius: 10px;
            color: {{MUTED}};
        }
        QTabWidget::pane {
            border: 1px solid {{BORDER}};
            border-radius: 14px;
            background-color: {{SURFACE}};
            margin-top: 8px;
        }
        QTabBar::tab {
            background-color: {{TAB_BG}};
            color: {{MUTED}};
            padding: 10px 20px;
            margin-right: 8px;
            border-radius: 10px;
            font-weight: 600;
            font-size: 13px;
            min-height: 20px;
        }
        QTabBar::tab:selected {
            background-color: {{PRIMARY}};
            color: #FFFFFF;
        }
        QTabBar::tab:hover:!selected {
            background-color: {{BTN_HOVER}};
            color: {{TEXT}};
        }
        QFrame[card="true"] {
            background-color: {{CARD}};
            border: 1px solid {{BORDER}};
            border-radius: 12px;
        }
        QLineEdit, QPlainTextEdit, QTextEdit, QListWidget {
            background-color: {{INPUT_BG}};
            color: {{TEXT}};
            border: 1px solid {{BORDER}};
            border-radius: 8px;
            padding: 8px 12px;
            selection-background-color: {{PRIMARY}};
            selection-color: #FFFFFF;
        }
        QLineEdit { min-height: 22px; }
        QLineEdit:focus, QPlainTextEdit:focus, QListWidget:focus {
            border: 1.5px solid {{PRIMARY}};
        }
        QListWidget::item {
            border-bottom: 1px solid {{BORDER}};
            padding: 4px;
        }
        QListWidget::item:selected {
            background-color: {{PRIMARY}};
            color: #FFFFFF;
            border-radius: 8px;
        }
        QComboBox {
            background-color: {{INPUT_BG}};
            color: {{TEXT}};
            border: 1px solid {{BORDER}};
            border-radius: 8px;
            padding: 8px 12px;
            min-height: 22px;
        }
        QComboBox:hover { border-color: {{PRIMARY}}; }
        QComboBox::drop-down {
            subcontrol-origin: padding;
            subcontrol-position: top right;
            width: 30px;
            border-left: 1px solid {{BORDER}};
        }
        QComboBox::down-arrow {
            width: 0px;
            height: 0px;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 6px solid {{MUTED}};
        }
        QComboBox QAbstractItemView {
            background-color: {{CARD}};
            color: {{TEXT}};
            border: 1px solid {{BORDER}};
            border-radius: 8px;
            padding: 4px;
            selection-background-color: {{PRIMARY}};
            selection-color: #FFFFFF;
            outline: 0;
        }
        QPushButton {
            background-color: {{BTN_BG}};
            color: {{TEXT}};
            border: 1px solid {{BORDER}};
            border-radius: 8px;
            padding: 8px 16px;
            min-height: 20px;
            font-weight: 600;
        }
        QPushButton:hover { background-color: {{BTN_HOVER}}; }
        QPushButton[primary="true"] {
            background-color: {{PRIMARY}};
            color: #FFFFFF;
            border: none;
        }
        QPushButton[primary="true"]:hover { background-color: {{PRIMARY_HOVER}}; }
        QPushButton[danger="true"] {
            background-color: #E05A5A;
            color: #FFFFFF;
            border: none;
        }
        QPushButton[danger="true"]:hover { background-color: #C94646; }
        QPushButton[accent="true"] {
            background-color: {{ACCENT}};
            color: #FFFFFF;
            border: none;
        }
        QPushButton[accent="true"]:hover { background-color: {{ACCENT_HOVER}}; }
        QPushButton[activeChoice="true"] {
            background-color: {{PRIMARY}};
            color: #FFFFFF;
            border: 2px solid {{PRIMARY}};
        }
        QPushButton:disabled,
        QPushButton[primary="true"]:disabled,
        QPushButton[danger="true"]:disabled,
        QPushButton[accent="true"]:disabled {
            background-color: {{TAB_BG}};
            color: {{MUTED}};
            border: 1px solid {{BORDER}};
        }
        QProgressBar {
            background-color: {{INPUT_BG}};
            border: 1px solid {{BORDER}};
            border-radius: 8px;
            height: 20px;
            text-align: center;
            color: {{TEXT}};
            font-weight: 600;
        }
        QProgressBar::chunk {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 {{PRIMARY}}, stop:1 {{SECONDARY}});
            border-radius: 7px;
        }
        QCheckBox { spacing: 8px; color: {{TEXT}}; }
        QCheckBox::indicator {
            width: 18px;
            height: 18px;
            border-radius: 5px;
            border: 2px solid {{MUTED}};
            background-color: {{INPUT_BG}};
        }
        QCheckBox::indicator:hover { border-color: {{PRIMARY}}; }
        QCheckBox::indicator:checked {
            background-color: {{PRIMARY}};
            border: 2px solid {{PRIMARY}};
        }
        QLabel[appTitle="true"] { font-size: 20px; font-weight: 700; color: {{TEXT}}; }
        QLabel[title="true"] { font-size: 16px; font-weight: 700; color: {{TEXT}}; }
        QLabel[section="true"] { font-size: 14px; font-weight: 700; color: {{TEXT}}; }
        QLabel[muted="true"] { color: {{MUTED}}; font-size: 12px; }
    )";

    css.replace("{{BG}}", bg)
       .replace("{{SURFACE}}", surface)
       .replace("{{CARD}}", card)
       .replace("{{INPUT_BG}}", inputBg)
       .replace("{{BORDER}}", border)
       .replace("{{TEXT}}", text)
       .replace("{{MUTED}}", muted)
       .replace("{{BTN_BG}}", btnBg)
       .replace("{{BTN_HOVER}}", btnHover)
       .replace("{{TAB_BG}}", tabBg)
       .replace("{{PREVIEW_BG}}", previewBg)
       .replace("{{PRIMARY}}", p.primary)
       .replace("{{PRIMARY_HOVER}}", p.primaryHover)
       .replace("{{SECONDARY}}", p.secondary)
       .replace("{{ACCENT}}", p.accent)
       .replace("{{ACCENT_HOVER}}", p.accentHover);
    return css;
}


// เปลี่ยน QMessageBox มาตรฐานทุกหน้าให้เป็น ModernAlertDialog อัตโนมัติ

