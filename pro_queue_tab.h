#pragma once
#include "app_style_lang.h"
#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QComboBox>
#include <QCheckBox>
#include <QTextEdit>
#include <QProgressBar>
#include <QFileDialog>
#include <QProcess>
#include <QCoreApplication>
#include <QApplication>
#include <QClipboard>
#include <QSettings>
#include <QStandardPaths>
#include <QUrl>
#include <QRegularExpression>

class ProQueueTab : public QWidget {
public:
    explicit ProQueueTab(QWidget *parent = nullptr) : QWidget(parent) {
        auto *root = new QVBoxLayout(this);
        root->setContentsMargins(20, 18, 20, 18);
        root->setSpacing(14);

        // Header
        auto *headerRow = new QHBoxLayout();
        titleLbl = new QLabel(this);
        titleLbl->setProperty("title", true);
        autoPasteBadge = new QLabel(this);
        autoPasteBadge->setProperty("muted", true);
        headerRow->addWidget(titleLbl);
        headerRow->addStretch();
        headerRow->addWidget(autoPasteBadge);
        root->addLayout(headerRow);

        // Card 1: Add Link + Queue List
        auto *qCard = new QFrame(this);
        qCard->setProperty("card", true);
        auto *qLay = new QVBoxLayout(qCard);
        qLay->setContentsMargins(16, 14, 16, 14);
        qLay->setSpacing(10);

        addHintLbl = new QLabel(this);
        addHintLbl->setProperty("muted", true);
        qLay->addWidget(addHintLbl);

        auto *inputRow = new QHBoxLayout();
        inputRow->setSpacing(10);
        urlInput = new QLineEdit(this);
        pasteBtn = new QPushButton(this);
        addBtn = new QPushButton(this);
        addBtn->setProperty("primary", true);
        inputRow->addWidget(urlInput, 1);
        inputRow->addWidget(pasteBtn);
        inputRow->addWidget(addBtn);
        qLay->addLayout(inputRow);

        queueList = new QListWidget(this);
        queueList->setMinimumHeight(140);
        qLay->addWidget(queueList, 1);

        auto *listActionRow = new QHBoxLayout();
        queueCountLbl = new QLabel(this);
        queueCountLbl->setProperty("muted", true);
        removeBtn = new QPushButton(this);
        clearBtn = new QPushButton(this);
        listActionRow->addWidget(queueCountLbl);
        listActionRow->addStretch();
        listActionRow->addWidget(removeBtn);
        listActionRow->addWidget(clearBtn);
        qLay->addLayout(listActionRow);

        root->addWidget(qCard, 1);

        // Card 2: Options & Path
        auto *optCard = new QFrame(this);
        optCard->setProperty("card", true);
        auto *optLay = new QVBoxLayout(optCard);
        optLay->setContentsMargins(16, 14, 16, 14);
        optLay->setSpacing(12);

        auto *row1 = new QHBoxLayout();
        row1->setSpacing(10);
        formatCombo = new QComboBox(this);
        formatCombo->addItem("MP4 (Best Video)", "mp4");
        formatCombo->addItem("MP3 (High Quality Audio)", "mp3");
        trimStartEdit = new QLineEdit(this);
        trimEndEdit = new QLineEdit(this);
        row1->addWidget(formatCombo, 2);
        row1->addWidget(trimStartEdit, 1);
        row1->addWidget(trimEndEdit, 1);
        optLay->addLayout(row1);

        auto *row2 = new QHBoxLayout();
        row2->setSpacing(16);
        metaChk = new QCheckBox(this);
        subChk = new QCheckBox(this);
        sponsorChk = new QCheckBox(this);
        row2->addWidget(metaChk);
        row2->addWidget(subChk);
        row2->addWidget(sponsorChk);
        row2->addStretch();
        optLay->addLayout(row2);

        auto *dirRow = new QHBoxLayout();
        dirRow->setSpacing(10);
        dirLbl = new QLabel(this);
        outDirEdit = new QLineEdit(this);
        browseBtn = new QPushButton(this);
        dirRow->addWidget(dirLbl);
        dirRow->addWidget(outDirEdit, 1);
        dirRow->addWidget(browseBtn);
        optLay->addLayout(dirRow);

        root->addWidget(optCard);

        // Progress & Actions
        progressBar = new QProgressBar(this);
        progressBar->setRange(0, 1000);
        statusLabel = new QLabel(this);
        statusLabel->setProperty("muted", true);
        root->addWidget(progressBar);
        root->addWidget(statusLabel);

        auto *btnRow = new QHBoxLayout();
        btnRow->setSpacing(10);
        startBtn = new QPushButton(this);
        startBtn->setProperty("primary", true);
        stopBtn = new QPushButton(this);
        stopBtn->setProperty("danger", true);
        stopBtn->setEnabled(false);
        openDirBtn = new QPushButton(this);
        toggleLogBtn = new QPushButton(this);
        btnRow->addWidget(startBtn);
        btnRow->addWidget(stopBtn);
        btnRow->addStretch();
        btnRow->addWidget(openDirBtn);
        btnRow->addWidget(toggleLogBtn);
        root->addLayout(btnRow);

        logBox = new QTextEdit(this);
        logBox->setReadOnly(true);
        logBox->setMaximumHeight(100);
        logBox->setVisible(false);
        root->addWidget(logBox);

        proc = new QProcess(this);
        loadSettings();
        setLanguage(true);

        connect(pasteBtn, &QPushButton::clicked, this, [this]() {
            urlInput->setText(QApplication::clipboard()->text().trimmed());
        });
        connect(addBtn, &QPushButton::clicked, this, [this]() { addUrlToList(urlInput->text()); });
        connect(urlInput, &QLineEdit::returnPressed, this, [this]() { addUrlToList(urlInput->text()); });
        connect(removeBtn, &QPushButton::clicked, this, [this]() {
            delete queueList->takeItem(queueList->currentRow());
            updateQueueCount();
        });
        connect(clearBtn, &QPushButton::clicked, this, [this]() {
            queueList->clear();
            updateQueueCount();
        });

        connect(browseBtn, &QPushButton::clicked, this, [this]() {
            QString d = QFileDialog::getExistingDirectory(this, isThai ? "เลือกโฟลเดอร์บันทึกไฟล์" : "Select Output Folder", outDirEdit->text());
            if (!d.isEmpty()) { outDirEdit->setText(d); saveSettings(); }
        });

        connect(toggleLogBtn, &QPushButton::clicked, this, [this]() { logBox->setVisible(!logBox->isVisible()); });
        connect(openDirBtn, &QPushButton::clicked, this, [this]() {
            QString d = outDirEdit->text().trimmed();
            if (!d.isEmpty()) QDir().mkpath(d);
            if (d.isEmpty()) d = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
            openFolderSafe(this, d, false);
        });

        connect(startBtn, &QPushButton::clicked, this, [this]() {
            saveSettings();
            if (!urlInput->text().trimmed().isEmpty()) addUrlToList(urlInput->text());
            if (queueList->count() == 0) {
                ModernAlertBridge::warning(this, isThai ? "ยังไม่มีรายการ" : "Queue Empty",
                    isThai ? "กรุณาวางลิงก์วิดีโอหรือเพลย์ลิสต์แล้วกดเพิ่มเข้าคิวก่อนครับ" : "Please add at least one video or playlist URL first.");
                return;
            }
            currentRow = -1;
            logBox->clear();
            startBtn->setEnabled(false);
            stopBtn->setEnabled(true);
            runNextRow();
        });

        connect(stopBtn, &QPushButton::clicked, this, [this]() {
            currentRow = queueList->count();
            if (proc->state() != QProcess::NotRunning) proc->kill();
            startBtn->setEnabled(true);
            stopBtn->setEnabled(false);
            statusLabel->setText(isThai ? "ยกเลิกการดาวน์โหลดแล้ว" : "Batch download cancelled.");
            stdoutBuf.clear();
            itemProgressPermille = 0;
            streamPhase = 0;
            progressBar->setValue(0);
        });

        connect(QApplication::clipboard(), &QClipboard::dataChanged, this, [this]() {
            if (!autoPasteEnabled) return;
            QString txt = QApplication::clipboard()->text().trimmed();
            if (txt.startsWith("http") && (txt.contains("youtube.com") || txt.contains("youtu.be") || txt.contains("tiktok.com") || txt.contains("facebook.com") || txt.contains("fb.watch"))) {
                addUrlToList(txt);
            }
        });

        connect(proc, &QProcess::readyReadStandardOutput, this, [this]() {
            stdoutBuf += QString::fromUtf8(proc->readAllStandardOutput());
            QStringList lines = stdoutBuf.split(QRegularExpression("[\r\n]"));
            stdoutBuf = lines.takeLast();

            static QRegularExpression rePct(R"(\[download\]\s+(\d+(?:\.\d+)?)%)");
            static QRegularExpression reSpeed(R"(at\s+(\S+))");
            static QRegularExpression reEta(R"(ETA\s+(\S+))");

            bool updatedProgress = false;
            bool stream1Finished = false;
            QString lastSpeed, lastEta;
            bool isPostProcessing = false;

            for (const QString &rawLine : lines) {
                QString line = rawLine.trimmed();
                if (line.isEmpty()) continue;

                if (line.startsWith("[download] Destination:")) {
                    QString lower = line.toLower();
                    bool isAux = lower.endsWith(".vtt") || lower.endsWith(".srt") ||
                                 lower.endsWith(".ass") || lower.endsWith(".lrc") ||
                                 lower.endsWith(".jpg") || lower.endsWith(".jpeg") ||
                                 lower.endsWith(".png") || lower.endsWith(".webp") ||
                                 lower.endsWith(".json");
                    if (!isAux) {
                        streamPhase++;
                        if (streamPhase >= 2 && itemProgressPermille < 820) {
                            itemProgressPermille = 820;
                            updatedProgress = true;
                        }
                    }
                    logBox->append(line);
                    continue;
                }

                if (line.contains("has already been downloaded")) {
                    streamPhase++;
                    itemProgressPermille = qMax(itemProgressPermille, (streamPhase <= 1) ? 800 : 940);
                    updatedProgress = true;
                    logBox->append(line);
                    continue;
                }

                auto mPct = rePct.match(line);
                if (mPct.hasMatch()) {
                    double pct = qBound(0.0, mPct.captured(1).toDouble(), 100.0);
                    int mapped = 0;
                    if (isAudioOnlyItem) {
                        mapped = static_cast<int>(pct * 9.2); // 0% -> 92%
                    } else {
                        if (streamPhase <= 1) {
                            mapped = static_cast<int>(pct * 8.0); // สตรีมหลัก 0% -> 80%
                            if (pct >= 99.9) stream1Finished = true;
                        } else {
                            mapped = 800 + static_cast<int>(pct * 1.4); // สตรีมเสียง 80% -> 94%
                        }
                    }
                    if (mapped > itemProgressPermille) {
                        itemProgressPermille = mapped;
                    }
                    auto ms = reSpeed.match(line);
                    if (ms.hasMatch()) lastSpeed = ms.captured(1);
                    auto me = reEta.match(line);
                    if (me.hasMatch()) lastEta = me.captured(1);
                    updatedProgress = true;
                    continue;
                }

                if (line.startsWith("[Merger]") || line.startsWith("[ExtractAudio]") ||
                    line.startsWith("[Fixup") || line.startsWith("[Metadata]") ||
                    line.startsWith("[EmbedThumbnail]") || line.startsWith("[EmbedSubtitle]") ||
                    line.startsWith("[VideoRemuxer]") || line.startsWith("[VideoConvertor]") ||
                    line.startsWith("[SponsorBlock]") || line.startsWith("[ModifyChapters]")) {
                    itemProgressPermille = qMax(itemProgressPermille, 965);
                    isPostProcessing = true;
                    logBox->append(line);
                    continue;
                }

                logBox->append(line);
            }

            if (isPostProcessing) {
                progressBar->setValue(itemProgressPermille);
                statusLabel->setText(QString(isThai ? "รายการที่ %1/%2 • กำลังรวมไฟล์ / แปลงไฟล์..." : "Item %1/%2 • Merging / converting...")
                    .arg(currentRow + 1).arg(queueList->count()));
            } else if (stream1Finished && !isAudioOnlyItem && streamPhase <= 1) {
                progressBar->setValue(itemProgressPermille);
                statusLabel->setText(QString(isThai ? "รายการที่ %1/%2 • โหลดวิดีโอเสร็จแล้ว กำลังดึงเสียงและรวมไฟล์..." : "Item %1/%2 • Video downloaded, fetching audio & merging...")
                    .arg(currentRow + 1).arg(queueList->count()));
            } else if (updatedProgress) {
                progressBar->setValue(itemProgressPermille);
                QString pctText = QString::number(itemProgressPermille / 10.0, 'f', 1);
                if (!lastSpeed.isEmpty() && !lastEta.isEmpty()) {
                    statusLabel->setText(QString(isThai ? "รายการที่ %1/%2 • %3% • ความเร็ว %4 • เหลือ %5" : "Item %1/%2 • %3% • %4 • ETA %5")
                        .arg(currentRow + 1).arg(queueList->count()).arg(pctText, lastSpeed, lastEta));
                } else {
                    statusLabel->setText(QString(isThai ? "รายการที่ %1/%2 • %3%" : "Item %1/%2 • %3%")
                        .arg(currentRow + 1).arg(queueList->count()).arg(pctText));
                }
            }
        });

        connect(proc, &QProcess::readyReadStandardError, this, [this]() {
            logBox->append(QString::fromUtf8(proc->readAllStandardError()).trimmed());
        });

        connect(proc, &QProcess::finished, this, [this](int code, QProcess::ExitStatus) {
            if (currentRow >= 0 && currentRow < queueList->count()) {
                auto *it = queueList->item(currentRow);
                QString raw = it->data(Qt::UserRole).toString();
                it->setText((code == 0 ? "✅ " : "❌ ") + raw);
            }
            runNextRow();
        });
    }

    void setAutoPasteEnabled(bool enabled) {
        autoPasteEnabled = enabled;
        updateAutoPasteBadge();
    }

    void setLanguage(bool thai) {
        isThai = thai;
        titleLbl->setText(thai ? "ดาวน์โหลดแบบกลุ่ม & เพลย์ลิสต์" : "Batch & Playlist Downloader");
        addHintLbl->setText(thai ? "วางลิงก์วิดีโอ YouTube / TikTok / Facebook หรือลิงก์ Playlist แล้วกด '+ เพิ่มเข้าคิว':" : "Paste a YouTube / TikTok / Facebook video or Playlist URL and click '+ Add to Queue':");
        urlInput->setPlaceholderText(thai ? "เช่น https://www.youtube.com/playlist?list=... หรือลิงก์คลิปเดี่ยว" : "e.g. https://www.youtube.com/playlist?list=... or single video URL");
        pasteBtn->setText(thai ? "วาง" : "Paste");
        addBtn->setText(thai ? "+ เพิ่มเข้าคิว" : "+ Add to Queue");
        removeBtn->setText(thai ? "ลบรายการที่เลือก" : "Remove Selected");
        clearBtn->setText(thai ? "ล้างคิวทั้งหมด" : "Clear All");
        trimStartEdit->setPlaceholderText(thai ? "เริ่ม เช่น 00:30 (เว้นว่าง=เต็ม)" : "Start e.g. 00:30 (optional)");
        trimEndEdit->setPlaceholderText(thai ? "ถึง เช่น 01:45" : "End e.g. 01:45");
        metaChk->setText(thai ? "ฝังปก + ข้อมูลเพลง (MP3)" : "Embed Cover & Metadata");
        subChk->setText(thai ? "ฝังซับไตเติล (TH/EN)" : "Embed Subtitles (TH/EN)");
        sponsorChk->setText(thai ? "ข้ามโฆษณาอัตโนมัติ" : "Skip Sponsors");
        dirLbl->setText(thai ? "บันทึกที่:" : "Save to:");
        browseBtn->setText(thai ? "เลือกโฟลเดอร์..." : "Browse...");
        startBtn->setText(thai ? "เริ่มดาวน์โหลดทั้งหมด" : "Start Batch Download");
        stopBtn->setText(thai ? "หยุด" : "Stop");
        openDirBtn->setText(thai ? "เปิดโฟลเดอร์" : "Open Folder");
        toggleLogBtn->setText(thai ? "แสดง/ซ่อน Log" : "Toggle Log");
        updateQueueCount();
        updateAutoPasteBadge();
        if (proc->state() == QProcess::NotRunning) statusLabel->setText(thai ? "พร้อมใช้งาน" : "Ready");
    }

private:
    void updateAutoPasteBadge() {
        if (autoPasteEnabled) {
            autoPasteBadge->setText(isThai ? "📋 ดักจับลิงก์อัตโนมัติ: เปิดอยู่ (ตั้งค่าได้ในแท็บตั้งค่า)"
                                           : "📋 Auto-Paste: ON (configure in Settings)");
        } else {
            autoPasteBadge->setText("");
        }
    }

    void addUrlToList(const QString &raw) {
        QString u = raw.trimmed();
        if (u.isEmpty()) return;
        for (int i = 0; i < queueList->count(); ++i) {
            if (queueList->item(i)->data(Qt::UserRole).toString() == u) {
                urlInput->clear();
                return;
            }
        }
        auto *item = new QListWidgetItem("⏳ " + u, queueList);
        item->setData(Qt::UserRole, u);
        urlInput->clear();
        updateQueueCount();
    }

    void updateQueueCount() {
        queueCountLbl->setText(isThai ? QString("รายการในคิวทั้งหมด: %1 รายการ").arg(queueList->count())
                                      : QString("Total items in queue: %1").arg(queueList->count()));
    }

    QString findYtDlp() const {
        return resolveManagedYtDlp();
    }

    void runNextRow() {
        currentRow++;
        if (currentRow >= queueList->count()) {
            startBtn->setEnabled(true);
            stopBtn->setEnabled(false);
            progressBar->setValue(1000);
            statusLabel->setText(isThai ? "ดาวน์โหลดครบทุกรายการเรียบร้อย!" : "All queued downloads completed!");
            ModernAlertBridge::information(this, isThai ? "เสร็จสิ้น" : "Completed",
                isThai ? "ดาวน์โหลดรายการในคิวทั้งหมดเรียบร้อยแล้วครับ" : "All items in the queue have been downloaded.");
            return;
        }
        auto *it = queueList->item(currentRow);
        QString url = it->data(Qt::UserRole).toString();
        it->setText("⬇️ " + url);
        queueList->setCurrentRow(currentRow);

        QString outDir = outDirEdit->text().trimmed();
        if (outDir.isEmpty()) outDir = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
        QDir().mkpath(outDir);

        QStringList args;
        args << "--newline"
             << "--no-playlist"
             << "--no-update"
             << "--trim-filenames" << "60"
             << "-o" << (outDir + "/%(title).60s.%(ext)s");

        QUrl parsedUrl(url);
        if (parsedUrl.isValid() && !parsedUrl.host().isEmpty()) {
            args << "--referer" << (parsedUrl.scheme() + "://" + parsedUrl.host() + "/");
        }

        QString ffmpegPath = QStandardPaths::findExecutable("ffmpeg");
        if (!ffmpegPath.isEmpty()) {
            args << "--ffmpeg-location" << ffmpegPath;
        }

        bool wantMp3 = (formatCombo->currentData().toString() == "mp3");
        if (wantMp3) {
            args << "-x" << "--audio-format" << "mp3" << "--audio-quality" << "0";
            if (metaChk->isChecked()) args << "--embed-thumbnail" << "--add-metadata";
        } else {
            args << "-f" << "bestvideo[vcodec^=avc]+bestaudio[ext=m4a]/bestvideo[vcodec^=hvc]+bestaudio[ext=m4a]/bestvideo[ext=mp4]+bestaudio[ext=m4a]/best[ext=mp4]/best"
                 << "--merge-output-format" << "mp4";
            if (subChk->isChecked()) args << "--embed-subs" << "--sub-langs" << "th,en";
        }
        if (sponsorChk->isChecked()) args << "--sponsorblock-remove" << "sponsor";
        QString s = trimStartEdit->text().trimmed();
        QString e = trimEndEdit->text().trimmed();
        if (!s.isEmpty() && !e.isEmpty()) args << "--download-sections" << QString("*%1-%2").arg(s, e);
        args << url;

        stdoutBuf.clear();
        itemProgressPermille = 0;
        streamPhase = 0;
        isAudioOnlyItem = wantMp3;
        progressBar->setValue(0);
        statusLabel->setText(QString(isThai ? "กำลังเริ่มรายการที่ %1/%2..." : "Starting item %1/%2...").arg(currentRow + 1).arg(queueList->count()));
        proc->start(findYtDlp(), args);
    }

    void loadSettings() {
        QSettings st("UniversalMediaDownloader", "ProSettings");
        outDirEdit->setText(st.value("outDir", QStandardPaths::writableLocation(QStandardPaths::DownloadLocation)).toString());
        formatCombo->setCurrentIndex(st.value("formatIdx", 0).toInt());
        metaChk->setChecked(st.value("meta", true).toBool());
        subChk->setChecked(st.value("sub", false).toBool());
        sponsorChk->setChecked(st.value("sponsor", false).toBool());
        autoPasteEnabled = st.value("autoPaste", false).toBool();
    }

    void saveSettings() {
        QSettings st("UniversalMediaDownloader", "ProSettings");
        st.setValue("outDir", outDirEdit->text().trimmed());
        st.setValue("formatIdx", formatCombo->currentIndex());
        st.setValue("meta", metaChk->isChecked());
        st.setValue("sub", subChk->isChecked());
        st.setValue("sponsor", sponsorChk->isChecked());
    }

    bool isThai = true;
    bool autoPasteEnabled = false;
    QLabel *titleLbl, *autoPasteBadge, *addHintLbl, *queueCountLbl, *dirLbl, *statusLabel;
    QCheckBox *metaChk, *subChk, *sponsorChk;
    QPushButton *pasteBtn, *addBtn, *removeBtn, *clearBtn, *browseBtn, *startBtn, *stopBtn, *openDirBtn, *toggleLogBtn;
    QLineEdit *urlInput, *trimStartEdit, *trimEndEdit, *outDirEdit;
    QListWidget *queueList;
    QComboBox *formatCombo;
    QProgressBar *progressBar;
    QTextEdit *logBox;
    QProcess *proc;
    int currentRow = -1;
    QString stdoutBuf;
    int itemProgressPermille = 0;
    int streamPhase = 0;
    bool isAudioOnlyItem = false;
};
