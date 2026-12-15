#include "app_style_lang.h"
#include <QTabWidget>
#include "media_tools_tab.h"
#include "pro_queue_tab.h"
#include "settings_tab.h"
#include "open_folder_helper.h"
#include <QApplication>
#include <QStyle>
#include <QStyleFactory>
#include <QStyleHints>
#include <QPalette>
#include <QMainWindow>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QComboBox>
#include <QProgressBar>
#include <QListWidget>
#include <QFileDialog>
#include <QProcess>
#include <QStandardPaths>
#include <QRegularExpression>
#include <QProcessEnvironment>
#include <QFileInfo>
#include <QDir>
#include <QIcon>
#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QPixmap>
#include <QPainter>
#include <QTimer>
#include <QUrl>
#include <QDesktopServices>

void applySystemTheme(QApplication &app) {
    app.setStyle(QStyleFactory::create("Fusion"));
    bool isDark = isSystemDarkMode();
    if (isDark) {
        QPalette darkPalette;
        darkPalette.setColor(QPalette::Window, QColor(32, 32, 32));
        darkPalette.setColor(QPalette::WindowText, QColor(240, 240, 240));
        darkPalette.setColor(QPalette::Base, QColor(24, 24, 24));
        darkPalette.setColor(QPalette::AlternateBase, QColor(42, 42, 42));
        darkPalette.setColor(QPalette::ToolTipBase, QColor(45, 45, 45));
        darkPalette.setColor(QPalette::ToolTipText, QColor(240, 240, 240));
        darkPalette.setColor(QPalette::Text, QColor(240, 240, 240));
        darkPalette.setColor(QPalette::PlaceholderText, QColor(150, 150, 150));
        darkPalette.setColor(QPalette::Button, QColor(50, 50, 50));
        darkPalette.setColor(QPalette::ButtonText, QColor(240, 240, 240));
        darkPalette.setColor(QPalette::BrightText, Qt::red);
        darkPalette.setColor(QPalette::Link, QColor(66, 165, 245));
        darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
        darkPalette.setColor(QPalette::HighlightedText, Qt::white);
        darkPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(127, 127, 127));
        darkPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(127, 127, 127));
        darkPalette.setColor(QPalette::Disabled, QPalette::WindowText, QColor(127, 127, 127));
        app.setPalette(darkPalette);
        app.setStyleSheet(
            "QLabel, QCheckBox, QRadioButton, QGroupBox { color: #F0F0F0; } "
            "QLineEdit, QComboBox, QTextEdit, QPlainTextEdit, QListWidget { color: #F0F0F0; background-color: #181818; border: 1px solid #444; }"
        );
    } else {
        app.setPalette(app.style()->standardPalette());
        app.setStyleSheet("");
    }
}

// หน้าต่างแจ้งเตือนแบบ Modern Card UI
class PremiumDialog : public QDialog {
public:
    enum Type { Success, Warning, Error };

    PremiumDialog(QWidget *parent, Type type, const QString &title,
                  const QString &message, const QString &detailText = "",
                  const QString &folderToOpen = "")
        : QDialog(parent) {
        setWindowTitle(title);
        setModal(true);
        setMinimumWidth(440);
        setMaximumWidth(540);

        bool isDark = isSystemDarkMode();

        QString accentColor, badgeBg, iconSymbol;
        if (type == Success) {
            accentColor = "#28CD41";
            badgeBg = isDark ? "rgba(40, 205, 65, 0.18)" : "rgba(40, 205, 65, 0.15)";
            iconSymbol = "✓";
        } else if (type == Warning) {
            accentColor = "#FF9F0A";
            badgeBg = isDark ? "rgba(255, 159, 10, 0.18)" : "rgba(255, 159, 10, 0.15)";
            iconSymbol = "!";
        } else {
            accentColor = "#FF453A";
            badgeBg = isDark ? "rgba(255, 69, 58, 0.18)" : "rgba(255, 69, 58, 0.15)";
            iconSymbol = "✕";
        }

        QString bgCard = isDark ? "#232326" : "#FFFFFF";
        QString borderCard = isDark ? "#38383D" : "#E0E0E5";
        QString textTitle = isDark ? "#F5F5F7" : "#1D1D1F";
        QString textBody = isDark ? "#AEAEB2" : "#515154";
        QString detailBg = isDark ? "#18181A" : "#F5F5F7";

        setStyleSheet(QString(R"(
            QDialog {
                background-color: %1;
                border: 1px solid %2;
            }
            QLabel#BadgeIcon {
                background-color: %3;
                color: %4;
                font-size: 24px;
                font-weight: bold;
                border-radius: 26px;
            }
            QLabel#DlgTitle {
                color: %5;
                font-size: 17px;
                font-weight: bold;
                background: transparent;
            }
            QLabel#DlgMsg {
                color: %6;
                font-size: 13.5px;
                line-height: 1.4;
                background: transparent;
            }
            QTextEdit#DlgDetail {
                background-color: %7;
                color: %6;
                border: 1px solid %2;
                border-radius: 8px;
                padding: 8px;
                font-family: monospace;
                font-size: 12px;
            }
            QPushButton#ActionPrimary {
                background-color: %4;
                color: white;
                border: none;
                border-radius: 8px;
                padding: 9px 22px;
                font-size: 13.5px;
                font-weight: bold;
            }
            QPushButton#ActionPrimary:hover {
                opacity: 0.9;
            }
            QPushButton#ActionSecondary {
                background-color: %7;
                color: %5;
                border: 1px solid %2;
                border-radius: 8px;
                padding: 9px 18px;
                font-size: 13.5px;
                font-weight: 600;
            }
            QPushButton#ActionSecondary:hover {
                border-color: %4;
            }
        )").arg(bgCard, borderCard, badgeBg, accentColor, textTitle, textBody, detailBg));

        QVBoxLayout *root = new QVBoxLayout(this);
        root->setContentsMargins(24, 24, 24, 20);
        root->setSpacing(16);

        QHBoxLayout *headerRow = new QHBoxLayout();
        headerRow->setSpacing(16);

        QLabel *badge = new QLabel(iconSymbol, this);
        badge->setObjectName("BadgeIcon");
        badge->setFixedSize(52, 52);
        badge->setAlignment(Qt::AlignCenter);

        QVBoxLayout *textCol = new QVBoxLayout();
        textCol->setSpacing(6);

        QLabel *titleLbl = new QLabel(title, this);
        titleLbl->setObjectName("DlgTitle");
        titleLbl->setWordWrap(true);

        QLabel *msgLbl = new QLabel(message, this);
        msgLbl->setObjectName("DlgMsg");
        msgLbl->setWordWrap(true);
        msgLbl->setTextInteractionFlags(Qt::TextSelectableByMouse);

        textCol->addWidget(titleLbl);
        textCol->addWidget(msgLbl);

        headerRow->addWidget(badge, 0, Qt::AlignTop);
        headerRow->addLayout(textCol, 1);
        root->addLayout(headerRow);

        if (!detailText.isEmpty()) {
            QTextEdit *detailBox = new QTextEdit(this);
            detailBox->setObjectName("DlgDetail");
            detailBox->setReadOnly(true);
            detailBox->setPlainText(detailText);
            detailBox->setMaximumHeight(120);
            root->addWidget(detailBox);
        }

        QHBoxLayout *btnRow = new QHBoxLayout();
        btnRow->setSpacing(10);
        btnRow->addStretch();

        if (!folderToOpen.isEmpty()) {
            QPushButton *openBtn = new QPushButton("เปิดโฟลเดอร์ที่บันทึก", this);
            openBtn->setObjectName("ActionSecondary");
            openBtn->setCursor(Qt::PointingHandCursor);
            connect(openBtn, &QPushButton::clicked, this, [this, folderToOpen]() {
                QProcess::startDetached("explorer.exe", QStringList() << QDir::toNativeSeparators(folderToOpen));
                accept();
            });
            btnRow->addWidget(openBtn);
        }

        QPushButton *okBtn = new QPushButton("ตกลง", this);
        okBtn->setObjectName("ActionPrimary");
        okBtn->setCursor(Qt::PointingHandCursor);
        okBtn->setDefault(true);
        connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
        btnRow->addWidget(okBtn);

        root->addLayout(btnRow);
    }

    static void showAlert(QWidget *parent, Type type, const QString &title,
                          const QString &message, const QString &detailText = "",
                          const QString &folderToOpen = "") {
        PremiumDialog dlg(parent, type, title, message, detailText, folderToOpen);
        dlg.exec();
    }
};

class DownloaderWindow : public QMainWindow {
    Q_OBJECT

public:
    DownloaderWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("Universal Media Downloader (YT / FB / TikTok / Web)");
        resize(940, 780);
        setMinimumSize(820, 680);

        previewDebounceTimer = new QTimer(this);
        previewDebounceTimer->setSingleShot(true);
        previewDebounceTimer->setInterval(450);

        setupUI();
        setupConnections();
        updateQualityOptions(0);
    }

private slots:
    void updateQualityOptions(int index) {
        qualityCombo->clear();
        if (index == 0) {
            qualityCombo->addItem("สูงสุดอัตโนมัติ (Best Available)", "best");
            qualityCombo->addItem("2160p (4K Ultra HD)", "2160");
            qualityCombo->addItem("1440p (2K Quad HD)", "1440");
            qualityCombo->addItem("1080p (Full HD)", "1080");
            qualityCombo->addItem("720p (HD)", "720");
            qualityCombo->addItem("480p (SD)", "480");
        } else {
            qualityCombo->addItem("320 kbps (คุณภาพสูงสุด)", "0");
            qualityCombo->addItem("256 kbps (คุณภาพสูง)", "2");
            qualityCombo->addItem("192 kbps (มาตรฐาน)", "5");
            qualityCombo->addItem("128 kbps (ประหยัดพื้นที่)", "7");
        }
    }

    void browseFolder() {
        QString dir = QFileDialog::getExistingDirectory(
            this,
            "เลือกโฟลเดอร์สำหรับบันทึกไฟล์",
            pathInput->text(),
            QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
        );
        if (!dir.isEmpty()) {
            pathInput->setText(dir);
        }
    }

    void onUrlTextChanged(const QString &text) {
        if (suppressAutoPreview) return;

        QString trimmed = text.trimmed();
        if (trimmed.startsWith("http://", Qt::CaseInsensitive) || trimmed.startsWith("https://", Qt::CaseInsensitive)) {
            previewDebounceTimer->start();
        } else {
            previewDebounceTimer->stop();
            if (previewProcess) {
                previewProcess->kill();
                previewProcess->deleteLater();
                previewProcess = nullptr;
            }
            previewCard->setVisible(false);
        }
    }

    void fetchUrlPreview() {
        QString url = urlInput->text().trimmed();
        if (!url.startsWith("http://", Qt::CaseInsensitive) && !url.startsWith("https://", Qt::CaseInsensitive)) {
            return;
        }

        previewGeneration++;
        int currentGen = previewGeneration;

        previewCard->setVisible(true);
        previewTitleLabel->setText("กำลังดึงข้อมูลตัวอย่างวิดีโอ...");
        previewMetaLabel->setText(url);
        previewThumbLabel->setPixmap(createPlaceholderPixmap(160, 90, "กำลังโหลดปก..."));

        QString ytId = extractYouTubeId(url);
        if (!ytId.isEmpty()) {
            QString fastThumb = QString("https://i.ytimg.com/vi/%1/mqdefault.jpg").arg(ytId);
            fetchThumbnailViaCurl(previewThumbLabel, fastThumb, currentGen, true, 160, 90);
        }

        if (previewProcess) {
            previewProcess->kill();
            previewProcess->deleteLater();
            previewProcess = nullptr;
        }

        QString ytdlpPath = findExecutable("yt-dlp");
        if (ytdlpPath.isEmpty()) return;

        previewProcess = new QProcess(this);
        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        env.insert("PATH", "/opt/homebrew/bin:/usr/local/bin:/usr/bin:" + env.value("PATH"));
        previewProcess->setProcessEnvironment(env);

        QStringList args;
        args << "--dump-json"
             << "--no-playlist"
             << "--no-download"
             << "--no-warnings"
             << "--no-update";

        QString browser = cookieCombo->currentData().toString();
        if (!browser.isEmpty()) {
            args << "--cookies-from-browser" << browser;
        }

        QUrl parsedUrl(url);
        if (parsedUrl.isValid() && !parsedUrl.host().isEmpty()) {
            args << "--referer" << (parsedUrl.scheme() + "://" + parsedUrl.host() + "/");
        }

        args << url;

        connect(previewProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, [this, currentGen, ytId](int exitCode, QProcess::ExitStatus) {
            if (!previewProcess) return;
            QByteArray out = previewProcess->readAllStandardOutput().trimmed();
            previewProcess->deleteLater();
            previewProcess = nullptr;

            if (currentGen != previewGeneration) return;

            if (exitCode != 0 || out.isEmpty()) {
                previewTitleLabel->setText("พร้อมดาวน์โหลดลิงก์นี้ (กดปุ่ม 'ค้นหา' เพื่อสแกนรายชื่อคลิปในหน้าเว็บ)");
                return;
            }

            QByteArray firstLine = out.split('\n').first();
            QJsonDocument doc = QJsonDocument::fromJson(firstLine);
            if (!doc.isObject()) return;

            QJsonObject obj = doc.object();
            QString title = obj.value("title").toString();
            QString uploader = obj.value("uploader").toString();
            if (uploader.isEmpty()) uploader = obj.value("channel").toString();
            QString duration = obj.value("duration_string").toString();
            QString extractor = obj.value("extractor_key").toString();

            if (!title.isEmpty()) {
                previewTitleLabel->setText(title);
            }
            previewMetaLabel->setText(QString("แหล่งที่มา: %1   •   ช่อง/เว็บ: %2   •   ความยาว: %3")
                .arg(extractor.isEmpty() ? "Web" : extractor)
                .arg(uploader.isEmpty() ? "ไม่ระบุ" : uploader)
                .arg(duration.isEmpty() ? "--:--" : duration));

            if (ytId.isEmpty()) {
                QString thumbUrl = obj.value("thumbnail").toString();
                if (thumbUrl.isEmpty()) {
                    QJsonArray thumbs = obj.value("thumbnails").toArray();
                    if (!thumbs.isEmpty()) {
                        thumbUrl = thumbs.last().toObject().value("url").toString();
                    }
                }
                if (!thumbUrl.isEmpty()) {
                    fetchThumbnailViaCurl(previewThumbLabel, thumbUrl, currentGen, true, 160, 90);
                } else {
                    previewThumbLabel->setPixmap(createPlaceholderPixmap(160, 90, "ไม่มีภาพปก"));
                }
            }
        });

        previewProcess->start(ytdlpPath, args);
    }

    void onSearchOrEnter() {
        QString input = urlInput->text().trimmed();
        if (input.isEmpty()) {
            PremiumDialog::showAlert(this, PremiumDialog::Warning, "ยังไม่ได้ระบุข้อมูล",
                "กรุณาพิมพ์คำค้นหา หรือวางลิงก์วิดีโอในช่องด้านบนก่อนครับ");
            return;
        }
        startSearchOrExtract(input);
    }

    void startSearchOrExtract(const QString &input) {
        QString ytdlpPath = findExecutable("yt-dlp");
        if (ytdlpPath.isEmpty()) {
            PremiumDialog::showAlert(this, PremiumDialog::Error, "ไม่พบโปรแกรม yt-dlp",
                "ไม่พบโปรแกรม yt-dlp ในระบบ กรุณาติดตั้ง yt-dlp ก่อนเริ่มใช้งาน");
            return;
        }

        if (searchProcess) {
            searchProcess->kill();
            searchProcess->deleteLater();
            searchProcess = nullptr;
        }

        bool isUrl = input.startsWith("http://", Qt::CaseInsensitive) || input.startsWith("https://", Qt::CaseInsensitive);

        searchGeneration++;
        searchList->clear();
        searchList->setVisible(true);
        searchLabel->setVisible(true);
        searchBtn->setEnabled(false);
        searchBtn->setText(isUrl ? "กำลังดึงรายการ..." : "กำลังค้นหา...");
        statusLabel->setText(isUrl
            ? "กำลังดึงรายชื่อวิดีโอจากลิงก์ (ยังไม่ดาวน์โหลด)..."
            : "กำลังค้นหาวิดีโอ: \"" + input + "\" ...");

        searchProcess = new QProcess(this);
        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        env.insert("PATH", "/opt/homebrew/bin:/usr/local/bin:/usr/bin:" + env.value("PATH"));
        searchProcess->setProcessEnvironment(env);

        QStringList args;
        if (isUrl) {
            args << input
                 << "--dump-json"
                 << "--flat-playlist"
                 << "--playlist-end" << "25"
                 << "--no-warnings"
                 << "--no-update";

            QString browser = cookieCombo->currentData().toString();
            if (!browser.isEmpty()) {
                args << "--cookies-from-browser" << browser;
            }

            QUrl parsedUrl(input);
            if (parsedUrl.isValid() && !parsedUrl.host().isEmpty()) {
                args << "--referer" << (parsedUrl.scheme() + "://" + parsedUrl.host() + "/");
            }
        } else {
            args << QString("ytsearch15:%1").arg(input)
                 << "--dump-json"
                 << "--flat-playlist"
                 << "--no-warnings"
                 << "--no-update";
        }

        connect(searchProcess, &QProcess::readyReadStandardOutput, this, &DownloaderWindow::onSearchOutput);
        connect(searchProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, &DownloaderWindow::onSearchFinished);

        searchProcess->start(ytdlpPath, args);
    }

    void onSearchOutput() {
        if (!searchProcess) return;
        QString fallbackUrl = urlInput->text().trimmed();

        while (searchProcess->canReadLine()) {
            QByteArray line = searchProcess->readLine().trimmed();
            if (line.isEmpty()) continue;

            QJsonDocument doc = QJsonDocument::fromJson(line);
            if (!doc.isObject()) continue;

            QJsonObject obj = doc.object();
            QString title = obj.value("title").toString();
            QString uploader = obj.value("uploader").toString();
            if (uploader.isEmpty()) uploader = obj.value("channel").toString();
            if (uploader.isEmpty()) uploader = obj.value("extractor_key").toString();
            QString duration = obj.value("duration_string").toString();

            QString rawId = obj.value("id").toString();
            QString videoUrl = obj.value("webpage_url").toString();
            if (videoUrl.isEmpty()) videoUrl = obj.value("url").toString();

            QString videoId = extractYouTubeId(rawId);
            if (videoId.isEmpty()) videoId = extractYouTubeId(videoUrl);

            if (!videoId.isEmpty() && (videoUrl.isEmpty() || !videoUrl.startsWith("http"))) {
                videoUrl = "https://www.youtube.com/watch?v=" + videoId;
            } else if (videoUrl.isEmpty() && fallbackUrl.startsWith("http", Qt::CaseInsensitive)) {
                videoUrl = fallbackUrl;
            }

            QString thumbUrl;
            if (!videoId.isEmpty()) {
                thumbUrl = QString("https://i.ytimg.com/vi/%1/mqdefault.jpg").arg(videoId);
            } else {
                thumbUrl = obj.value("thumbnail").toString();
                if (thumbUrl.isEmpty()) {
                    QJsonArray thumbs = obj.value("thumbnails").toArray();
                    if (!thumbs.isEmpty()) {
                        thumbUrl = thumbs.last().toObject().value("url").toString();
                    }
                }
            }

            if (title.isEmpty()) title = videoUrl;

            if (!videoUrl.isEmpty()) {
                addSearchResultRow(title, uploader, duration, videoUrl, thumbUrl);
            }
        }
    }

    void onSearchFinished(int exitCode, QProcess::ExitStatus) {
        searchBtn->setEnabled(true);
        searchBtn->setText("ค้นหา");
        int count = searchList->count();
        if (count > 0) {
            statusLabel->setText(QString("พบ %1 รายการ (คลิกเพื่อเลือก หรือกดปุ่ม 'เริ่มดาวน์โหลด')").arg(count));
        } else if (exitCode == 0) {
            statusLabel->setText("ไม่พบวิดีโอในลิงก์หรือคำค้นหานี้");
        } else {
            statusLabel->setText("ไม่สามารถดึงรายชื่อได้ (หากเป็นเว็บที่ต้องล็อกอิน ลองเลือกสิทธิ์เบราว์เซอร์ก่อนกดค้นหา)");
        }
    }

    void onSearchItemClicked(QListWidgetItem *item) {
        if (!item) return;
        QString videoUrl = item->data(Qt::UserRole).toString();
        QString title = item->data(Qt::UserRole + 1).toString();

        suppressAutoPreview = true;
        urlInput->setText(videoUrl);
        suppressAutoPreview = false;

        statusLabel->setText("เลือกวิดีโอ: " + title + " (กดปุ่ม 'เริ่มดาวน์โหลด' เพื่อบันทึกไฟล์)");
    }

    void onSearchItemDoubleClicked(QListWidgetItem *item) {
        if (!item) return;
        onSearchItemClicked(item);
        startDownload();
    }

    void startDownload() {
        QString input = urlInput->text().trimmed();
        QString saveDir = pathInput->text().trimmed();

        if (input.isEmpty()) {
            PremiumDialog::showAlert(this, PremiumDialog::Warning, "ยังไม่ได้ระบุข้อมูล",
                "กรุณาวางลิงก์วิดีโอ หรือพิมพ์คำค้นหาก่อนเริ่มดาวน์โหลด");
            return;
        }

        if (!input.startsWith("http://", Qt::CaseInsensitive) && !input.startsWith("https://", Qt::CaseInsensitive)) {
            startSearchOrExtract(input);
            return;
        }

        if (saveDir.isEmpty()) {
            PremiumDialog::showAlert(this, PremiumDialog::Warning, "ยังไม่ได้เลือกโฟลเดอร์",
                "กรุณาเลือกตำแหน่งโฟลเดอร์สำหรับบันทึกไฟล์ก่อนครับ");
            return;
        }

        QString ytdlpPath = findExecutable("yt-dlp");
        QString ffmpegPath = findExecutable("ffmpeg");

        if (ytdlpPath.isEmpty()) {
            PremiumDialog::showAlert(this, PremiumDialog::Error, "ไม่พบโปรแกรม yt-dlp",
                "ไม่พบโปรแกรม yt-dlp ในระบบ กรุณาติดตั้ง yt-dlp ก่อนเริ่มใช้งาน");
            return;
        }

        setControlsEnabled(false);
        progressBar->setValue(0);
        statusLabel->setText("กำลังเชื่อมต่อเซิร์ฟเวอร์และดึงข้อมูลวิดีโอ...");
        lastErrorMessage.clear();
        lastDownloadedTitle.clear();

        if (process) {
            process->deleteLater();
            process = nullptr;
        }

        process = new QProcess(this);

        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        QString currentPath = env.value("PATH");
        env.insert("PATH", "/opt/homebrew/bin:/usr/local/bin:/usr/bin:" + currentPath);
        process->setProcessEnvironment(env);

        QStringList args;
        args << "--newline"
             << "--no-playlist"
             << "--trim-filenames" << "60"
             << "--no-update"
             << "-P" << saveDir
             << "-o" << "%(title).60s.%(ext)s";

        QString browser = cookieCombo->currentData().toString();
        if (!browser.isEmpty()) {
            args << "--cookies-from-browser" << browser;
        }

        QUrl parsedUrl(input);
        if (parsedUrl.isValid() && !parsedUrl.host().isEmpty()) {
            args << "--referer" << (parsedUrl.scheme() + "://" + parsedUrl.host() + "/");
        }

        if (!ffmpegPath.isEmpty()) {
            args << "--ffmpeg-location" << ffmpegPath;
        }

        if (formatCombo->currentIndex() == 0) { // MP4
            QString res = qualityCombo->currentData().toString();
            if (res == "best" || res == "2160" || res == "1440") {
                QString heightFilter = (res == "best") ? "" : QString("[height<=%1]").arg(res);
                args << "-f" << QString("bestvideo%1[vcodec^=avc]+bestaudio[ext=m4a]/bestvideo%1[vcodec^=hvc]+bestaudio[ext=m4a]/bestvideo%1+bestaudio/best%1[ext=mp4]/best%1/best").arg(heightFilter)
                     << "--merge-output-format" << "mp4";
            } else {
                args << "-f" << QString("bestvideo[height<=%1][vcodec^=avc]+bestaudio[ext=m4a]/best[height<=%1][ext=mp4]/best[height<=%1]/best").arg(res)
                     << "--merge-output-format" << "mp4";
            }
        } else { // MP3
            QString audioQuality = qualityCombo->currentData().toString();
            args << "-x"
                 << "--audio-format" << "mp3"
                 << "--audio-quality" << audioQuality;
        }

        args << input;

        connect(process, &QProcess::readyReadStandardOutput, this, &DownloaderWindow::onProcessOutput);
        connect(process, &QProcess::readyReadStandardError, this, &DownloaderWindow::onProcessError);
        connect(process, &QProcess::errorOccurred, this, &DownloaderWindow::onProcessStartError);
        connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, &DownloaderWindow::onProcessFinished);

        process->start(ytdlpPath, args);
    }

    void cancelDownload() {
        if (process) {
            isCanceling = true;
            if (process->state() != QProcess::NotRunning) {
                process->terminate();
                if (!process->waitForFinished(1500)) {
                    process->kill();
                }
            }
            statusLabel->setText("ยกเลิกการดาวน์โหลดแล้ว");
            progressBar->setValue(0);
            setControlsEnabled(true);
        }
    }

    void onProcessStartError(QProcess::ProcessError error) {
        if (isCanceling) return;
        setControlsEnabled(true);
        progressBar->setValue(0);
        statusLabel->setText("ไม่สามารถเริ่มการทำงานได้");
        PremiumDialog::showAlert(this, PremiumDialog::Error, "ข้อผิดพลาดระบบ",
            "ไม่สามารถเรียกใช้งานตัวดาวน์โหลดได้ กรุณาตรวจสอบสิทธิ์ของไฟล์โปรแกรม",
            QString("ProcessError Code: %1").arg(error));
    }

    void onProcessOutput() {
        if (!process) return;
        while (process->canReadLine()) {
            QByteArray rawLine = process->readLine();
            QString line = QString::fromUtf8(rawLine);
            if (line.contains(QChar(0xFFFD))) line = QString::fromLocal8Bit(rawLine);
            line = line.trimmed();

            if (line.startsWith("[download] Destination:")) {
                QFileInfo fi(line.mid(23).trimmed());
                lastDownloadedTitle = fi.fileName();
            } else if (line.startsWith("[Merger] Merging formats into")) {
                QString pathPart = line.mid(30).trimmed().remove('"');
                QFileInfo fi(pathPart);
                lastDownloadedTitle = fi.fileName();
            } else if (line.startsWith("[ExtractAudio] Destination:")) {
                QFileInfo fi(line.mid(27).trimmed());
                lastDownloadedTitle = fi.fileName();
            }

            static QRegularExpression regex(R"(\[download\]\s+(\d+(?:\.\d+)?)%(?:\s+of\s+([^\s]+))?(?:\s+at\s+([^\s]+))?)");
            QRegularExpressionMatch match = regex.match(line);

            if (match.hasMatch()) {
                double percent = match.captured(1).toDouble();
                QString size = match.captured(2);
                QString speed = match.captured(3);

                progressBar->setValue(static_cast<int>(percent));

                QString info = QString("กำลังดาวน์โหลด: %1%").arg(percent, 0, 'f', 1);
                if (!size.isEmpty()) info += QString("  |  ขนาดไฟล์: %1").arg(size);
                if (!speed.isEmpty()) info += QString("  |  ความเร็ว: %1").arg(speed);
                statusLabel->setText(info);
            } else if (line.contains("[Merger]")) {
                progressBar->setValue(99);
                statusLabel->setText("กำลังรวมไฟล์วิดีโอและเสียง...");
            } else if (line.contains("[ExtractAudio]")) {
                progressBar->setValue(99);
                statusLabel->setText("กำลังแปลงไฟล์เสียงเป็น MP3...");
            }
        }
    }

    void onProcessError() {
        if (!process) return;
        QString err = QString::fromUtf8(process->readAllStandardError()).trimmed();
        for (const QString &line : err.split('\n')) {
            if (line.contains("ERROR:", Qt::CaseInsensitive)) {
                lastErrorMessage += line + "\n";
            }
        }
    }

    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus) {
        setControlsEnabled(true);

        if (isCanceling) {
            isCanceling = false;
            return;
        }

        if (exitStatus == QProcess::NormalExit && exitCode == 0) {
            progressBar->setValue(100);
            statusLabel->setText("ดาวน์โหลดและบันทึกไฟล์เสร็จสมบูรณ์!");

            QString fileInfoText = lastDownloadedTitle.isEmpty()
                ? QString("บันทึกไฟล์ลงในโฟลเดอร์:\n%1").arg(pathInput->text())
                : QString("ชื่อไฟล์: %1\nตำแหน่งบันทึก: %2").arg(lastDownloadedTitle, pathInput->text());

            ModernAlertDialog::showAlert(this, "ดาวน์โหลดสำเร็จ", "ดาวน์โหลดและบันทึกไฟล์เสร็จสมบูรณ์!", ModernAlertDialog::Success, pathInput->text().trimmed());
        } else {
            progressBar->setValue(0);
            statusLabel->setText("เกิดข้อผิดพลาดในการดาวน์โหลด");
            QString detail = lastErrorMessage.isEmpty()
                ? "ไม่พบรายละเอียดข้อผิดพลาดเพิ่มเติมจาก yt-dlp"
                : lastErrorMessage.trimmed();

            PremiumDialog::showAlert(this, PremiumDialog::Error,
                "ดาวน์โหลดไม่สำเร็จ",
                "ไม่สามารถดึงไฟล์จากลิงก์นี้ได้ กรุณาตรวจสอบลิงก์ การเชื่อมต่ออินเทอร์เน็ต หรือเลือกสิทธิ์เบราว์เซอร์สำหรับเว็บที่ต้องล็อกอิน",
                detail);
        }
    }

private:
    QLineEdit *urlInput;
    QPushButton *searchBtn;
    QFrame *previewCard;
    QLabel *previewThumbLabel;
    QLabel *previewTitleLabel;
    QLabel *previewMetaLabel;
    QLabel *searchLabel;
    QListWidget *searchList;
    QComboBox *formatCombo;
    QComboBox *qualityCombo;
    QComboBox *cookieCombo;
    QLineEdit *pathInput;
    QPushButton *browseBtn;
    QProgressBar *progressBar;
    QLabel *statusLabel;
    QPushButton *downloadBtn;
    QPushButton *cancelBtn;
    QProcess *process = nullptr;
    QProcess *searchProcess = nullptr;
    QProcess *previewProcess = nullptr;
    QTimer *previewDebounceTimer = nullptr;
    QString lastErrorMessage;
    QString lastDownloadedTitle;
    bool isCanceling = false;
    bool suppressAutoPreview = false;
    int searchGeneration = 0;
    int previewGeneration = 0;

    QString extractYouTubeId(const QString &str) {
        if (str.isEmpty()) return "";
        static QRegularExpression idRegex(R"((?:v=|\/|youtu\.be\/|^)([0-9A-Za-z_-]{11})(?:[?&\/]|$))");
        QRegularExpressionMatch match = idRegex.match(str);
        if (match.hasMatch()) {
            return match.captured(1);
        }
        return "";
    }

    QPixmap createPlaceholderPixmap(int w = 140, int h = 78, const QString &text = "กำลังโหลดปก...") {
        QPixmap pix(w, h);
        pix.fill(QColor(48, 48, 54));
        QPainter p(&pix);
        p.setPen(QColor(170, 170, 175));
        p.drawText(pix.rect(), Qt::AlignCenter, text);
        return pix;
    }

    void addSearchResultRow(const QString &title, const QString &uploader, const QString &duration,
                            const QString &videoUrl, const QString &thumbUrl) {
        QListWidgetItem *item = new QListWidgetItem(searchList);
        item->setData(Qt::UserRole, videoUrl);
        item->setData(Qt::UserRole + 1, title);
        item->setSizeHint(QSize(0, 92));

        QWidget *rowWidget = new QWidget();
        rowWidget->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        QHBoxLayout *rowLayout = new QHBoxLayout(rowWidget);
        rowLayout->setContentsMargins(6, 6, 8, 6);
        rowLayout->setSpacing(12);

        QLabel *thumbLabel = new QLabel(rowWidget);
        thumbLabel->setFixedSize(140, 78);
        thumbLabel->setScaledContents(true);
        thumbLabel->setStyleSheet("border-radius: 6px; background-color: #303036;");
        thumbLabel->setPixmap(createPlaceholderPixmap(140, 78, thumbUrl.isEmpty() ? "วิดีโอ" : "กำลังโหลดปก..."));

        QVBoxLayout *textLayout = new QVBoxLayout();
        textLayout->setSpacing(4);
        textLayout->setContentsMargins(0, 2, 0, 2);

        QLabel *titleLbl = new QLabel(title, rowWidget);
        titleLbl->setWordWrap(true);
        titleLbl->setStyleSheet("font-size: 14px; font-weight: bold; background: transparent;");

        QString metaText = QString("ช่อง/เว็บ: %1   •   ความยาว: %2")
            .arg(uploader.isEmpty() ? "ไม่ระบุ" : uploader)
            .arg(duration.isEmpty() ? "--:--" : duration);
        QLabel *metaLbl = new QLabel(metaText, rowWidget);
        metaLbl->setStyleSheet("font-size: 12px; color: #999999; background: transparent;");

        textLayout->addWidget(titleLbl);
        textLayout->addWidget(metaLbl);
        textLayout->addStretch();

        rowLayout->addWidget(thumbLabel);
        rowLayout->addLayout(textLayout, 1);

        searchList->setItemWidget(item, rowWidget);

        if (!thumbUrl.isEmpty()) {
            fetchThumbnailViaCurl(thumbLabel, thumbUrl, searchGeneration, false, 140, 78);
        }
    }

    void fetchThumbnailViaCurl(QLabel *thumbLabel, const QString &url, int gen, bool isPreview, int w, int h) {
        QProcess *curlProc = new QProcess(this);
        QStringList args;
        args << "-s" << "-L" << "--max-time" << "8" << url;

        connect(curlProc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, [this, curlProc, thumbLabel, gen, isPreview, w, h](int exitCode, QProcess::ExitStatus) {
            QByteArray imgData = curlProc->readAllStandardOutput();
            curlProc->deleteLater();

            if (isPreview) {
                if (gen != previewGeneration) return;
            } else {
                if (gen != searchGeneration) return;
            }

            if (exitCode != 0 || imgData.isEmpty()) return;

            QPixmap pix;
            if (pix.loadFromData(imgData)) {
                QPixmap scaled = pix.scaled(w, h, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
                int x = (scaled.width() - w) / 2;
                int y = (scaled.height() - h) / 2;
                thumbLabel->setPixmap(scaled.copy(x, y, w, h));
            }
        });

        curlProc->start("curl", args);
    }

    void populateInstalledBrowsers() {
        cookieCombo->clear();
        cookieCombo->addItem("ไม่ต้องใช้ (คลิปสาธารณะทั่วไป)", "");

        struct BrowserInfo {
            QString label;
            QString ytdlpName;
            QStringList profilePaths;
        };

        QString home = QDir::homePath();
        QString localApp = qEnvironmentVariable("LOCALAPPDATA", home + "/AppData/Local");
        QString roamingApp = qEnvironmentVariable("APPDATA", home + "/AppData/Roaming");

        QList<BrowserInfo> browsers = {
            {"Brave Browser", "brave", {
                localApp + "/BraveSoftware/Brave-Browser/User Data",
                home + "/.config/BraveSoftware/Brave-Browser",
                home + "/Library/Application Support/BraveSoftware/Brave-Browser"
            }},
            {"Google Chrome", "chrome", {
                localApp + "/Google/Chrome/User Data",
                home + "/.config/google-chrome",
                home + "/Library/Application Support/Google/Chrome"
            }},
            {"Microsoft Edge", "edge", {
                localApp + "/Microsoft/Edge/User Data",
                home + "/.config/microsoft-edge",
                home + "/Library/Application Support/Microsoft Edge"
            }},
            {"Mozilla Firefox", "firefox", {
                roamingApp + "/Mozilla/Firefox/Profiles",
                home + "/.mozilla/firefox",
                home + "/snap/firefox/common/.mozilla/firefox",
                home + "/Library/Application Support/Firefox/Profiles"
            }},
            {"Chromium", "chromium", {
                localApp + "/Chromium/User Data",
                home + "/.config/chromium",
                home + "/snap/chromium/common/chromium"
            }},
            {"Opera", "opera", {
                roamingApp + "/Opera Software/Opera Stable",
                roamingApp + "/Opera Software/Opera GX Stable",
                home + "/.config/opera",
                home + "/Library/Application Support/com.operasoftware.Opera"
            }},
            {"Vivaldi", "vivaldi", {
                localApp + "/Vivaldi/User Data",
                home + "/.config/vivaldi",
                home + "/Library/Application Support/Vivaldi"
            }}
        };

        for (const auto &b : browsers) {
            for (const QString &p : b.profilePaths) {
                if (QDir(p).exists()) {
                    cookieCombo->addItem("ดึงจาก " + b.label, b.ytdlpName);
                    break;
                }
            }
        }
    }
    QString findExecutable(const QString &name) {
        if (name == "yt-dlp") return resolveManagedYtDlp();
        QStringList searchPaths = {
            "/opt/homebrew/bin/" + name,
            "/usr/local/bin/" + name,
            "/usr/bin/" + name
        };
        for (const QString &path : searchPaths) {
            if (QFileInfo::exists(path) && QFileInfo(path).isExecutable()) {
                return path;
            }
        }
        return QStandardPaths::findExecutable(name);
    }

    void setupUI() {
        QWidget *central = new QWidget(this);
        QWidget *shell = new QWidget(this);
        auto *shellLay = new QVBoxLayout(shell);
        shellLay->setContentsMargins(16, 14, 16, 16);
        shellLay->setSpacing(0);

        QTabWidget *mainTabs = new QTabWidget(shell);
        auto *batchTab = new ProQueueTab(this);
        auto *studioTab = new MediaToolsTab(this);
        auto *settingsTab = new SettingsTab(this);

        mainTabs->addTab(central, "ดาวน์โหลด");
        mainTabs->addTab(batchTab, "ดาวน์โหลดแบบกลุ่ม");
        mainTabs->addTab(studioTab, "สตูดิโอตัดต่อ");
        mainTabs->addTab(settingsTab, "ตั้งค่า");

        auto *langBtn = new QPushButton("🌐 ไทย / EN", this);
        langBtn->setCursor(Qt::PointingHandCursor);
        mainTabs->setCornerWidget(langBtn, Qt::TopRightCorner);

        static bool currentThai = true;
        connect(langBtn, &QPushButton::clicked, this, [mainTabs, central, batchTab, studioTab, settingsTab, langBtn]() {
            currentThai = !currentThai;
            mainTabs->setTabText(0, currentThai ? "ดาวน์โหลด" : "Downloader");
            mainTabs->setTabText(1, currentThai ? "ดาวน์โหลดแบบกลุ่ม" : "Batch && Queue");
            mainTabs->setTabText(2, currentThai ? "สตูดิโอตัดต่อ" : "Media Studio");
            mainTabs->setTabText(3, currentThai ? "ตั้งค่า" : "Settings");
            translateTab1Widgets(central, currentThai);
            batchTab->setLanguage(currentThai);
            studioTab->setLanguage(currentThai);
            settingsTab->setLanguage(currentThai);
            langBtn->setText(currentThai ? "🌐 ไทย / EN" : "🌐 EN / ไทย");
        });

        if (!qApp->property("umdEnforcerInstalled").toBool()) {
            qApp->setProperty("umdEnforcerInstalled", true);
            qApp->installEventFilter(new AppThemeEnforcer(qApp));
        }

        auto applyTheme = [this, central, studioTab, settingsTab]() {
            bool dark = isEffectiveDarkMode();
            this->setStyleSheet("");
            qApp->setStyleSheet(getModernThemeStyle(dark, getSavedThemePalette()));
            clearTab1HardcodedStyles(central);
            applyWindowsTitleBarTheme(this, dark);
            studioTab->refreshTheme();
            settingsTab->refreshSelectionStates();
        };
        settingsTab->onThemeChanged = applyTheme;
        settingsTab->onAutoPasteChanged = [batchTab](bool enabled) {
            batchTab->setAutoPasteEnabled(enabled);
        };

        #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
        connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, this, [applyTheme](Qt::ColorScheme) {
            if (getSavedThemeMode() == 0) applyTheme();
        });
#endif

        shellLay->addWidget(mainTabs);
        setCentralWidget(shell);

        // รันหลังจาก Constructor ของ DownloaderWindow สร้างช่องกรอกและปุ่มในหน้าแรกครบทั้งหมดแล้ว
        QTimer::singleShot(0, this, [applyTheme, central]() {
            if (central->layout()) central->layout()->setContentsMargins(20, 18, 20, 18);
            applyTheme();
        });

        central->setStyleSheet(R"(
            QLabel#TitleLabel {
                font-size: 20px;
                font-weight: bold;
            }
            QLabel#SectionLabel {
                font-size: 14px;
                font-weight: 600;
            }
            QFrame#PreviewCard {
                border: 1px solid palette(mid);
                border-radius: 8px;
                background-color: palette(alternate-base);
            }
            QLineEdit {
                padding: 8px 12px;
                border-radius: 6px;
                border: 1px solid palette(mid);
                background-color: palette(base);
                color: palette(text);
                font-size: 14px;
            }
            QLineEdit:focus {
                border: 1.5px solid #007AFF;
            }
            QListWidget {
                border-radius: 6px;
                border: 1px solid palette(mid);
                background-color: palette(base);
                color: palette(text);
                padding: 4px;
            }
            QListWidget::item {
                border-bottom: 1px solid palette(midlight);
                border-radius: 6px;
            }
            QListWidget::item:selected {
                background-color: #007AFF;
            }
            QComboBox {
                padding: 6px 12px;
                font-size: 14px;
            }
            QPushButton#SearchBtn {
                background-color: #5856D6;
                color: white;
                border: none;
                border-radius: 6px;
                font-weight: bold;
                padding: 8px 18px;
                font-size: 14px;
            }
            QPushButton#SearchBtn:hover {
                background-color: #4240B8;
            }
            QPushButton#BrowseBtn {
                padding: 8px 16px;
                font-size: 14px;
            }
            QPushButton#PrimaryBtn {
                background-color: #007AFF;
                color: white;
                border: none;
                border-radius: 6px;
                font-weight: bold;
                padding: 10px 24px;
                font-size: 14px;
            }
            QPushButton#PrimaryBtn:hover {
                background-color: #0062CC;
            }
            QPushButton#PrimaryBtn:disabled {
                background-color: palette(mid);
                color: palette(dark);
            }
            QPushButton#CancelBtn {
                background-color: #FF3B30;
                color: white;
                border: none;
                border-radius: 6px;
                padding: 10px 20px;
                font-size: 14px;
            }
            QPushButton#CancelBtn:disabled {
                background-color: palette(button);
                color: palette(mid);
            }
            QProgressBar {
                border: 1px solid palette(mid);
                border-radius: 6px;
                text-align: center;
                height: 26px;
                background-color: palette(base);
                color: palette(text);
                font-size: 13px;
                font-weight: bold;
            }
            QProgressBar::chunk {
                background-color: #34C759;
                border-radius: 5px;
            }
        )");

        QVBoxLayout *mainLayout = new QVBoxLayout(central);
        mainLayout->setContentsMargins(28, 22, 28, 22);
        mainLayout->setSpacing(12);

        QLabel *titleLabel = new QLabel("Universal Media Downloader", this);
        titleLabel->setObjectName("TitleLabel");
        mainLayout->addWidget(titleLabel);

        QLabel *urlLabel = new QLabel("ค้นหาวิดีโอ YouTube หรือวางลิงก์ (YouTube / Facebook / TikTok / เว็บภายนอก):", this);
        urlLabel->setObjectName("SectionLabel");
        mainLayout->addWidget(urlLabel);

        QHBoxLayout *searchBarLayout = new QHBoxLayout();
        searchBarLayout->setSpacing(10);

        urlInput = new QLineEdit(this);
        urlInput->setMinimumHeight(38);
        urlInput->setPlaceholderText("พิมพ์คำค้นหา หรือวางลิงก์วิดีโอจาก YouTube, Facebook, TikTok, X, Instagram, เว็บทั่วไป...");
        urlInput->setClearButtonEnabled(true);

        searchBtn = new QPushButton("ค้นหา", this);
        searchBtn->setObjectName("SearchBtn");
        searchBtn->setMinimumHeight(38);

        searchBarLayout->addWidget(urlInput);
        searchBarLayout->addWidget(searchBtn);
        mainLayout->addLayout(searchBarLayout);

        previewCard = new QFrame(this);
        previewCard->setObjectName("PreviewCard");
        previewCard->setVisible(false);
        QHBoxLayout *previewLayout = new QHBoxLayout(previewCard);
        previewLayout->setContentsMargins(10, 10, 12, 10);
        previewLayout->setSpacing(14);

        previewThumbLabel = new QLabel(previewCard);
        previewThumbLabel->setFixedSize(160, 90);
        previewThumbLabel->setScaledContents(true);
        previewThumbLabel->setStyleSheet("border-radius: 6px; background-color: #303036;");

        QVBoxLayout *previewTextLayout = new QVBoxLayout();
        previewTextLayout->setSpacing(4);
        previewTitleLabel = new QLabel("กำลังโหลดข้อมูล...", previewCard);
        previewTitleLabel->setWordWrap(true);
        previewTitleLabel->setStyleSheet("font-size: 14px; font-weight: bold; background: transparent;");

        previewMetaLabel = new QLabel("", previewCard);
        previewMetaLabel->setStyleSheet("font-size: 12px; color: #999999; background: transparent;");

        previewTextLayout->addWidget(previewTitleLabel);
        previewTextLayout->addWidget(previewMetaLabel);
        previewTextLayout->addStretch();

        previewLayout->addWidget(previewThumbLabel);
        previewLayout->addLayout(previewTextLayout, 1);
        mainLayout->addWidget(previewCard);

        searchLabel = new QLabel("รายการวิดีโอที่พบ (คลิกเพื่อเลือก หรือกดปุ่ม 'เริ่มดาวน์โหลด'):", this);
        searchLabel->setObjectName("SectionLabel");
        searchLabel->setVisible(false);
        mainLayout->addWidget(searchLabel);

        searchList = new QListWidget(this);
        searchList->setMinimumHeight(240);
        searchList->setVisible(false);
        mainLayout->addWidget(searchList, 1);

        QGridLayout *optionsGrid = new QGridLayout();
        optionsGrid->setHorizontalSpacing(16);
        optionsGrid->setVerticalSpacing(6);

        QLabel *formatLabel = new QLabel("รูปแบบไฟล์:", this);
        formatLabel->setObjectName("SectionLabel");
        QLabel *qualityLabel = new QLabel("ความละเอียด / คุณภาพ:", this);
        qualityLabel->setObjectName("SectionLabel");
        QLabel *cookieLabel = new QLabel("สิทธิ์เบราว์เซอร์ (สำหรับเว็บ/FB ที่ต้องล็อกอิน):", this);
        cookieLabel->setObjectName("SectionLabel");

        formatCombo = new QComboBox(this);
        formatCombo->setMinimumHeight(36);
        formatCombo->addItem("MP4 (วิดีโอพร้อมเสียง)");
        formatCombo->addItem("MP3 (ไฟล์เสียงเท่านั้น)");

        qualityCombo = new QComboBox(this);
        qualityCombo->setMinimumHeight(36);

        cookieCombo = new QComboBox(this);
        cookieCombo->setMinimumHeight(36);
        populateInstalledBrowsers();

        optionsGrid->addWidget(formatLabel, 0, 0);
        optionsGrid->addWidget(qualityLabel, 0, 1);
        optionsGrid->addWidget(cookieLabel, 0, 2);
        optionsGrid->addWidget(formatCombo, 1, 0);
        optionsGrid->addWidget(qualityCombo, 1, 1);
        optionsGrid->addWidget(cookieCombo, 1, 2);
        optionsGrid->setColumnStretch(0, 2);
        optionsGrid->setColumnStretch(1, 2);
        optionsGrid->setColumnStretch(2, 2);
        mainLayout->addLayout(optionsGrid);

        QLabel *folderLabel = new QLabel("ตำแหน่งที่บันทึกไฟล์:", this);
        folderLabel->setObjectName("SectionLabel");
        mainLayout->addWidget(folderLabel);

        QHBoxLayout *folderLayout = new QHBoxLayout();
        folderLayout->setSpacing(10);
        pathInput = new QLineEdit(this);
        pathInput->setMinimumHeight(38);
        pathInput->setReadOnly(true);
        QString defaultDownloads = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
        pathInput->setText(defaultDownloads);

        browseBtn = new QPushButton("เลือกโฟลเดอร์...", this);
        browseBtn->setObjectName("BrowseBtn");
        browseBtn->setMinimumHeight(38);
        folderLayout->addWidget(pathInput);
        folderLayout->addWidget(browseBtn);
        mainLayout->addLayout(folderLayout);

        progressBar = new QProgressBar(this);
        progressBar->setRange(0, 100);
        progressBar->setValue(0);
        mainLayout->addWidget(progressBar);

        statusLabel = new QLabel("พร้อมใช้งาน — พิมพ์คำค้นหาหรือวางลิงก์ได้เลย", this);
        statusLabel->setStyleSheet("font-size: 13px;");
        mainLayout->addWidget(statusLabel);

        QHBoxLayout *btnLayout = new QHBoxLayout();
        btnLayout->setSpacing(12);
        btnLayout->addStretch();

        cancelBtn = new QPushButton("ยกเลิก", this);
        cancelBtn->setObjectName("CancelBtn");
        cancelBtn->setMinimumHeight(40);
        cancelBtn->setEnabled(false);

        downloadBtn = new QPushButton("เริ่มดาวน์โหลด", this);
        downloadBtn->setObjectName("PrimaryBtn");
        downloadBtn->setMinimumHeight(40);

        btnLayout->addWidget(cancelBtn);
        btnLayout->addWidget(downloadBtn);
        mainLayout->addLayout(btnLayout);
    }

    void setupConnections() {
        connect(formatCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &DownloaderWindow::updateQualityOptions);
        connect(browseBtn, &QPushButton::clicked, this, &DownloaderWindow::browseFolder);
        connect(urlInput, &QLineEdit::textChanged, this, &DownloaderWindow::onUrlTextChanged);
        connect(previewDebounceTimer, &QTimer::timeout, this, &DownloaderWindow::fetchUrlPreview);
        connect(searchBtn, &QPushButton::clicked, this, &DownloaderWindow::onSearchOrEnter);
        connect(urlInput, &QLineEdit::returnPressed, this, &DownloaderWindow::onSearchOrEnter);
        connect(searchList, &QListWidget::itemClicked, this, &DownloaderWindow::onSearchItemClicked);
        connect(searchList, &QListWidget::itemDoubleClicked, this, &DownloaderWindow::onSearchItemDoubleClicked);
        connect(downloadBtn, &QPushButton::clicked, this, &DownloaderWindow::startDownload);
        connect(cancelBtn, &QPushButton::clicked, this, &DownloaderWindow::cancelDownload);
    }

    void setControlsEnabled(bool enabled) {
        urlInput->setEnabled(enabled);
        searchBtn->setEnabled(enabled);
        searchList->setEnabled(enabled);
        formatCombo->setEnabled(enabled);
        qualityCombo->setEnabled(enabled);
        cookieCombo->setEnabled(enabled);
        browseBtn->setEnabled(enabled);
        downloadBtn->setEnabled(enabled);
        cancelBtn->setEnabled(!enabled);
    }
};

int main(int argc, char *argv[]) {
    qputenv("PYTHONUTF8", "1");
    qputenv("PYTHONIOENCODING", "utf-8");
    QApplication app(argc, argv);
    QString appDir = QDir::toNativeSeparators(QCoreApplication::applicationDirPath());
    qputenv("PATH", (appDir + ";" + qEnvironmentVariable("PATH")).toUtf8());
    applySystemTheme(app);
    #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    QObject::connect(app.styleHints(), &QStyleHints::colorSchemeChanged, &app, [&app]() { applySystemTheme(app); });
#endif
    app.setApplicationName("YT Media Downloader");

    QString iconPath = QCoreApplication::applicationDirPath() + "/../Resources/AppIcon.icns";
    if (QFileInfo::exists(iconPath)) {
        app.setWindowIcon(QIcon(iconPath));
    }

    DownloaderWindow window;
    window.show();
    return app.exec();
}

#include "main.moc"
