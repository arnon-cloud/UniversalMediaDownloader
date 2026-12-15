#pragma once
#include "app_style_lang.h"
#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QAbstractButton>
#include <QProgressBar>
#include <QTextEdit>
#include <QProcess>
#include <QCoreApplication>
#include <QFileInfo>
#include <QSettings>
#include <QPainter>
#include <QList>
#include <functional>

class PastelToggleSwitch : public QAbstractButton {
public:
    explicit PastelToggleSwitch(QWidget *parent = nullptr) : QAbstractButton(parent) {
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
        setFixedSize(50, 26);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        bool on = isChecked();
        bool dark = isEffectiveDarkMode();
        const PastelPalette &pal = getPastelPalettes()[getSavedThemePalette()];

        QColor trackCol = on
            ? QColor(pal.primary)
            : (dark ? QColor("#334155") : QColor("#CBD5E1"));
        QColor borderCol = on
            ? QColor(pal.primary)
            : (dark ? QColor("#475569") : QColor("#94A3B8"));

        p.setPen(QPen(borderCol, 1.5));
        p.setBrush(trackCol);
        p.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 12, 12);

        int knobSize = 18;
        int knobX = on ? (width() - knobSize - 4) : 4;
        int knobY = (height() - knobSize) / 2;

        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#FFFFFF"));
        p.drawEllipse(knobX, knobY, knobSize, knobSize);
    }
};

class SettingsTab : public QWidget {
public:
    explicit SettingsTab(QWidget *parent = nullptr) : QWidget(parent) {
        auto *root = new QVBoxLayout(this);
        root->setContentsMargins(20, 18, 20, 18);
        root->setSpacing(14);

        titleLbl = new QLabel(this);
        titleLbl->setProperty("title", true);
        root->addWidget(titleLbl);

        // ===== การ์ด 1: ธีมสีพาสเทล 5 โทน + โหมดมืด/สว่าง/อัตโนมัติ =====
        auto *themeCard = new QFrame(this);
        themeCard->setProperty("card", true);
        auto *themeLay = new QVBoxLayout(themeCard);
        themeLay->setContentsMargins(16, 14, 16, 14);
        themeLay->setSpacing(12);

        themeSecLbl = new QLabel(this);
        themeSecLbl->setProperty("section", true);
        themeLay->addWidget(themeSecLbl);

        modeLbl = new QLabel(this);
        modeLbl->setProperty("muted", true);
        themeLay->addWidget(modeLbl);

        auto *modeRow = new QHBoxLayout();
        modeRow->setSpacing(10);
        for (int m = 0; m < 3; ++m) {
            auto *btn = new QPushButton(this);
            btn->setCursor(Qt::PointingHandCursor);
            modeBtns.append(btn);
            modeRow->addWidget(btn);
            connect(btn, &QPushButton::clicked, this, [this, m]() {
                setSavedThemeMode(m);
                refreshSelectionStates();
                if (onThemeChanged) onThemeChanged();
            });
        }
        modeRow->addStretch();
        themeLay->addLayout(modeRow);

        paletteLbl = new QLabel(this);
        paletteLbl->setProperty("muted", true);
        themeLay->addWidget(paletteLbl);

        auto *palRow = new QHBoxLayout();
        palRow->setSpacing(10);
        const auto &palettes = getPastelPalettes();
        for (int i = 0; i < palettes.size(); ++i) {
            auto *btn = new QPushButton(this);
            btn->setCursor(Qt::PointingHandCursor);
            btn->setMinimumHeight(40);
            paletteBtns.append(btn);
            palRow->addWidget(btn, 1);
            connect(btn, &QPushButton::clicked, this, [this, i]() {
                setSavedThemePalette(i);
                refreshSelectionStates();
                if (onThemeChanged) onThemeChanged();
            });
        }
        themeLay->addLayout(palRow);
        root->addWidget(themeCard);

        // ===== การ์ด 2: ตัวดักจับลิงก์อัตโนมัติ (ปุ่มสวิตช์เปิด-ปิดชัดเจน) =====
        auto *autoCard = new QFrame(this);
        autoCard->setProperty("card", true);
        auto *autoLay = new QVBoxLayout(autoCard);
        autoLay->setContentsMargins(16, 14, 16, 14);
        autoLay->setSpacing(10);

        autoSecLbl = new QLabel(this);
        autoSecLbl->setProperty("section", true);
        autoLay->addWidget(autoSecLbl);

        auto *toggleRow = new QHBoxLayout();
        toggleRow->setSpacing(12);
        autoPasteToggle = new PastelToggleSwitch(this);
        autoPasteStateLbl = new QLabel(this);
        autoPasteTextLbl = new QLabel(this);
        toggleRow->addWidget(autoPasteToggle);
        toggleRow->addWidget(autoPasteStateLbl);
        toggleRow->addWidget(autoPasteTextLbl, 1);
        autoLay->addLayout(toggleRow);

        autoPasteDescLbl = new QLabel(this);
        autoPasteDescLbl->setProperty("muted", true);
        autoPasteDescLbl->setWordWrap(true);
        autoLay->addWidget(autoPasteDescLbl);
        root->addWidget(autoCard);

        // ===== การ์ด 3: อัปเดตตัวช่วยดาวน์โหลด (yt-dlp) =====
        auto *updCard = new QFrame(this);
        updCard->setProperty("card", true);
        auto *updLay = new QVBoxLayout(updCard);
        updLay->setContentsMargins(16, 14, 16, 14);
        updLay->setSpacing(10);

        updSecLbl = new QLabel(this);
        updSecLbl->setProperty("section", true);
        updDescLbl = new QLabel(this);
        updDescLbl->setProperty("muted", true);
        updDescLbl->setWordWrap(true);

        auto *updRow = new QHBoxLayout();
        updRow->setSpacing(10);
        updateBtn = new QPushButton(this);
        updateBtn->setProperty("primary", true);
        updStatusLbl = new QLabel(this);
        updStatusLbl->setProperty("muted", true);
        updRow->addWidget(updateBtn);
        updRow->addWidget(updStatusLbl, 1);

        updProgress = new QProgressBar(this);
        updProgress->setRange(0, 100);
        updProgress->setValue(0);
        updProgress->setVisible(false);

        updLogBox = new QTextEdit(this);
        updLogBox->setReadOnly(true);
        updLogBox->setMaximumHeight(100);
        updLogBox->setVisible(false);

        updLay->addWidget(updSecLbl);
        updLay->addWidget(updDescLbl);
        updLay->addLayout(updRow);
        updLay->addWidget(updProgress);
        updLay->addWidget(updLogBox);
        root->addWidget(updCard);

        root->addStretch();

        // ค่าเริ่มต้นปิด (false) เพื่อไม่ให้ดึงลิงก์ที่ผู้ใช้ก๊อปส่งแชตเข้ามาในคิวโดยไม่ได้ตั้งใจ
        QSettings st("UniversalMediaDownloader", "ProSettings");
        autoPasteToggle->setChecked(st.value("autoPaste", false).toBool());

        connect(autoPasteToggle, &QAbstractButton::toggled, this, [this](bool checked) {
            QSettings s("UniversalMediaDownloader", "ProSettings");
            s.setValue("autoPaste", checked);
            updateAutoPasteStateLabel();
            if (onAutoPasteChanged) onAutoPasteChanged(checked);
        });

        updProc = new QProcess(this);
        connect(updateBtn, &QPushButton::clicked, this, [this]() {
            if (updProc->state() != QProcess::NotRunning) return;
            updLogBox->clear();
            updLogBox->setVisible(true);
            updProgress->setVisible(true);
            updProgress->setRange(0, 0);
            updateBtn->setEnabled(false);
            updStatusLbl->setText(isThai ? "กำลังตรวจสอบและอัปเดตตัวช่วยดาวน์โหลด..." : "Checking and updating download engine...");
            updProc->start(findYtDlp(), QStringList() << "-U");
        });

        connect(updProc, &QProcess::readyReadStandardOutput, this, [this]() {
            updLogBox->append(QString::fromUtf8(updProc->readAllStandardOutput()).trimmed());
        });
        connect(updProc, &QProcess::readyReadStandardError, this, [this]() {
            updLogBox->append(QString::fromUtf8(updProc->readAllStandardError()).trimmed());
        });
        connect(updProc, &QProcess::finished, this, [this](int code, QProcess::ExitStatus) {
            updateBtn->setEnabled(true);
            updProgress->setRange(0, 100);
            updProgress->setValue(code == 0 ? 100 : 0);
            updStatusLbl->setText(code == 0
                ? (isThai ? "อัปเดตตัวช่วยดาวน์โหลดเสร็จสิ้น!" : "Download engine updated successfully!")
                : (isThai ? "อัปเดตไม่สำเร็จ กรุณาตรวจสอบ Log ด้านล่าง" : "Update failed. Please check log below."));
        });

        setLanguage(true);
        refreshSelectionStates();
    }

    std::function<void()> onThemeChanged;
    std::function<void(bool)> onAutoPasteChanged;

    void setLanguage(bool thai) {
        isThai = thai;
        titleLbl->setText(thai ? "ตั้งค่าโปรแกรม" : "Application Settings");
        themeSecLbl->setText(thai ? "🎨 ธีมสีและโหมดการแสดงผล" : "🎨 Appearance & Pastel Themes");
        modeLbl->setText(thai ? "โหมดความสว่าง (ใช้ได้กับทุกธีมสีพาสเทล):" : "Color Mode (applies to every pastel theme):");
        modeBtns[0]->setText(thai ? "🖥️ อัตโนมัติตาม Windows" : "🖥️ Auto (Windows)");
        modeBtns[1]->setText(thai ? "☀️ โหมดสว่าง (Light)" : "☀️ Light Mode");
        modeBtns[2]->setText(thai ? "🌙 โหมดมืด (Dark)" : "🌙 Dark Mode");

        paletteLbl->setText(thai ? "เลือกโทนสีพาสเทล (5 โทน):" : "Select Pastel Color Palette (5 Themes):");
        const auto &palettes = getPastelPalettes();
        for (int i = 0; i < palettes.size() && i < paletteBtns.size(); ++i) {
            paletteBtns[i]->setText("● " + (thai ? palettes[i].nameTh : palettes[i].nameEn));
        }

        autoSecLbl->setText(thai ? "📋 ตัวดักจับลิงก์อัตโนมัติ (Auto-Paste Clipboard)" : "📋 Auto-Paste Clipboard");
        autoPasteTextLbl->setText(thai ? "ดักจับลิงก์เข้าคิวอัตโนมัติเมื่อคัดลอก (Ctrl+C)" : "Auto-add copied video links (Ctrl+C) to Batch Queue");
        autoPasteDescLbl->setText(thai
            ? "เมื่อเปิดใช้งาน ทุกครั้งที่คุณคัดลอกลิงก์ YouTube / TikTok / Facebook ระบบจะส่งลิงก์ไปต่อคิวในหน้า 'ดาวน์โหลดแบบกลุ่ม' ให้อัตโนมัติ (แนะนำให้ปิดไว้เป็นค่าเริ่มต้น และเปิดเฉพาะตอนต้องการคัดลอกหลายคลิปพร้อมกัน)"
            : "When enabled, copying any YouTube, TikTok, or Facebook link automatically adds it to the 'Batch & Queue' tab (recommended OFF by default; turn ON when collecting multiple links).");

        updSecLbl->setText(thai ? "🔄 อัปเดตตัวช่วยดาวน์โหลด (yt-dlp Engine)" : "🔄 Download Engine Update (yt-dlp)");
        updDescLbl->setText(thai
            ? "อัปเดตตัวดึงข้อมูลวิดีโอเป็นเวอร์ชันล่าสุด เพื่อให้สามารถดาวน์โหลดจาก YouTube, TikTok และ Facebook ได้อย่างต่อเนื่อง"
            : "Keep the core download engine up to date to maintain compatibility with YouTube, TikTok, and Facebook.");
        updateBtn->setText(thai ? "อัปเดตตัวช่วยดาวน์โหลด" : "Update Download Engine");
        if (updProc->state() == QProcess::NotRunning && (updStatusLbl->text().isEmpty() || updStatusLbl->text() == "พร้อมตรวจสอบเวอร์ชันล่าสุด" || updStatusLbl->text() == "Ready to check for updates")) {
            updStatusLbl->setText(thai ? "พร้อมตรวจสอบเวอร์ชันล่าสุด" : "Ready to check for updates");
        }
        refreshSelectionStates();
    }

    void refreshSelectionStates() {
        int curMode = getSavedThemeMode();
        for (int m = 0; m < modeBtns.size(); ++m) {
            modeBtns[m]->setProperty("activeChoice", m == curMode);
        }

        int curPal = getSavedThemePalette();
        const auto &palettes = getPastelPalettes();
        bool dark = isEffectiveDarkMode();
        for (int i = 0; i < paletteBtns.size() && i < palettes.size(); ++i) {
            const auto &p = palettes[i];
            if (i == curPal) {
                paletteBtns[i]->setStyleSheet(QString(
                    "background-color: %1; color: #FFFFFF; border: 2px solid %2; border-radius: 10px; font-weight: 700;")
                    .arg(p.primary, dark ? "#FFFFFF" : "#1E293B"));
            } else {
                paletteBtns[i]->setStyleSheet(QString(
                    "background-color: %1; color: %2; border: 1.5px solid %3; border-radius: 10px; font-weight: 600;")
                    .arg(dark ? p.darkBtn : p.lightTab, p.primary, p.primary));
            }
        }
        autoPasteToggle->update();
        updateAutoPasteStateLabel();
    }

private:
    void updateAutoPasteStateLabel() {
        bool on = autoPasteToggle->isChecked();
        const auto &pal = getPastelPalettes()[getSavedThemePalette()];
        autoPasteStateLbl->setText(on ? (isThai ? "เปิดอยู่" : "ON") : (isThai ? "ปิดอยู่" : "OFF"));
        autoPasteStateLbl->setStyleSheet(on
            ? QString("background: transparent; color: %1; font-weight: 700;").arg(pal.primary)
            : "background: transparent; color: #94A3B8; font-weight: 600;");
    }

    QString findYtDlp() const {
        return resolveManagedYtDlp();
    }

    bool isThai = true;
    QLabel *titleLbl, *themeSecLbl, *modeLbl, *paletteLbl;
    QLabel *autoSecLbl, *autoPasteStateLbl, *autoPasteTextLbl, *autoPasteDescLbl;
    QLabel *updSecLbl, *updDescLbl, *updStatusLbl;
    QList<QPushButton*> modeBtns;
    QList<QPushButton*> paletteBtns;
    PastelToggleSwitch *autoPasteToggle;
    QPushButton *updateBtn;
    QProgressBar *updProgress;
    QTextEdit *updLogBox;
    QProcess *updProc;
};
