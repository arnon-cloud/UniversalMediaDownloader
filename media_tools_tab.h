#pragma once
#include "app_style_lang.h"
#ifdef Q_OS_WIN
#ifdef _WIN32
#include <mmsystem.h>
#endif
#endif

#include <QWidget>
#include <QDialog>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QTextEdit>
#include <QProgressBar>
#include <QFileDialog>
#include <QProcess>
#include <QCoreApplication>
#include <QPainter>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QKeyEvent>
#include <QPixmap>
#include <QTimer>
#include <QElapsedTimer>
#include <QDir>
#include <QSettings>
#include <QStandardPaths>
#include <QList>
#include <QRegularExpression>
#include <functional>
#include <algorithm>

inline QString secToTimecode(int totalSec) {
    if (totalSec < 0) totalSec = 0;
    int h = totalSec / 3600;
    int m = (totalSec % 3600) / 60;
    int s = totalSec % 60;
    return QString("%1:%2:%3").arg(h, 2, 10, QChar('0')).arg(m, 2, 10, QChar('0')).arg(s, 2, 10, QChar('0'));
}

inline int timecodeToSec(const QString &tc) {
    QStringList p = tc.trimmed().split(':');
    if (p.size() == 3) return p[0].toInt() * 3600 + p[1].toInt() * 60 + p[2].toInt();
    if (p.size() == 2) return p[0].toInt() * 60 + p[1].toInt();
    return tc.toInt();
}

// หน้าต่างพรีวิวแบบเต็มจอ / ขยายใหญ่ พร้อมรองรับเปอร์เซ็นต์ขนาดจอแสดงผลและปุ่ม Esc
class FullscreenPreviewDialog : public QDialog {
public:
    explicit FullscreenPreviewDialog(QWidget *parent = nullptr, bool thai = true)
        : QDialog(parent), isThai(thai) {
        setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
        setModal(false);
        setProperty("skipModernAlert", true);

        auto *root = new QVBoxLayout(this);
        root->setContentsMargins(16, 14, 16, 14);
        root->setSpacing(10);

        auto *topBar = new QHBoxLayout();
        topBar->setSpacing(10);

        infoLbl = new QLabel(this);
        infoLbl->setProperty("section", true);

        scaleLbl = new QLabel(this);
        scaleLbl->setProperty("muted", true);

        scaleCombo = new QComboBox(this);
        scaleCombo->addItem("50%", 50);
        scaleCombo->addItem("75%", 75);
        scaleCombo->addItem("100%", 100);
        scaleCombo->setCurrentIndex(2);

        closeBtn = new QPushButton(this);
        closeBtn->setProperty("danger", true);
        connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);

        topBar->addWidget(infoLbl);
        topBar->addStretch();
        topBar->addWidget(scaleLbl);
        topBar->addWidget(scaleCombo);
        topBar->addWidget(closeBtn);
        root->addLayout(topBar);

        stageArea = new QWidget(this);
        auto *stageLay = new QVBoxLayout(stageArea);
        stageLay->setContentsMargins(0, 0, 0, 0);
        stageLay->setAlignment(Qt::AlignCenter);

        canvasLbl = new QLabel(stageArea);
        canvasLbl->setProperty("preview", true);
        canvasLbl->setAlignment(Qt::AlignCenter);
        stageLay->addWidget(canvasLbl);

        root->addWidget(stageArea, 1);

        connect(scaleCombo, &QComboBox::currentIndexChanged, this, [this]() {
            int pct = scaleCombo->currentData().toInt();
            if (pct <= 0) pct = 100;
            if (onScaleChanged) onScaleChanged(pct);
            applyScaleGeometry();
            refreshPixmap();
        });

        setLanguage(isThai);
    }

    std::function<void(int)> onScaleChanged;

    void setScalePercent(int pct) {
        for (int i = 0; i < scaleCombo->count(); ++i) {
            if (scaleCombo->itemData(i).toInt() == pct) {
                if (scaleCombo->currentIndex() != i) {
                    scaleCombo->blockSignals(true);
                    scaleCombo->setCurrentIndex(i);
                    scaleCombo->blockSignals(false);
                }
                break;
            }
        }
        applyScaleGeometry();
        refreshPixmap();
    }

    int getScalePercent() const {
        int v = scaleCombo->currentData().toInt();
        return v > 0 ? v : 100;
    }

    void setRawFrame(const QPixmap &raw) {
        rawPixmap = raw;
        refreshPixmap();
    }

    void setStatusText(const QString &txt) {
        infoLbl->setText(txt);
    }

    void setLanguage(bool thai) {
        isThai = thai;
        scaleLbl->setText(thai ? "ขนาดหน้าจอพรีวิว:" : "Preview Screen Size:");
        closeBtn->setText(thai ? "✕ ออกเต็มจอ (Esc)" : "✕ Exit Fullscreen (Esc)");
    }

    void openFullscreen() {
        applyWindowsTitleBarTheme(this, isEffectiveDarkMode());
        showFullScreen();
        QTimer::singleShot(30, this, [this]() {
            applyScaleGeometry();
            refreshPixmap();
        });
    }

protected:
    void resizeEvent(QResizeEvent *ev) override {
        QDialog::resizeEvent(ev);
        applyScaleGeometry();
        refreshPixmap();
    }

    void keyPressEvent(QKeyEvent *ev) override {
        if (ev->key() == Qt::Key_Escape) {
            close();
            return;
        }
        QDialog::keyPressEvent(ev);
    }

private:
    void applyScaleGeometry() {
        QSize avail = stageArea->size();
        if (avail.width() < 50 || avail.height() < 50) return;
        double factor = static_cast<double>(getScalePercent()) / 100.0;
        int w = std::max(160, static_cast<int>(avail.width() * factor));
        int h = std::max(120, static_cast<int>(avail.height() * factor));
        canvasLbl->setFixedSize(w, h);
    }

    void refreshPixmap() {
        if (rawPixmap.isNull()) {
            canvasLbl->setText(isThai ? "กำลังแสดงภาพพรีวิว..." : "Rendering preview...");
            return;
        }
        QSize target = canvasLbl->contentsRect().size();
        if (target.width() > 10 && target.height() > 10) {
            canvasLbl->setPixmap(rawPixmap.scaled(target, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
    }

    bool isThai = true;
    QPixmap rawPixmap;
    QWidget *stageArea;
    QLabel *infoLbl, *scaleLbl, *canvasLbl;
    QComboBox *scaleCombo;
    QPushButton *closeBtn;
};

#ifdef _WIN32
class WinWaveOutPlayer {
public:
    struct AudioBlock {
        WAVEHDR hdr{};
        QByteArray data;
    };

    ~WinWaveOutPlayer() { stop(); }

    bool start(int sampleRate = 44100, int channels = 2) {
        stop();
        WAVEFORMATEX wfx{};
        wfx.wFormatTag = WAVE_FORMAT_PCM;
        wfx.nChannels = static_cast<WORD>(channels);
        wfx.nSamplesPerSec = static_cast<DWORD>(sampleRate);
        wfx.wBitsPerSample = 16;
        wfx.nBlockAlign = (wfx.nChannels * wfx.wBitsPerSample) / 8;
        wfx.nAvgBytesPerSec = wfx.nSamplesPerSec * wfx.nBlockAlign;
        wfx.cbSize = 0;

        MMRESULT res = waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
        if (res != MMSYSERR_NOERROR) {
            hWaveOut = nullptr;
            return false;
        }
        return true;
    }

    void feed(const QByteArray &chunk) {
        if (!hWaveOut || chunk.isEmpty()) return;
        reclaimDone();
        pending.append(chunk);
        constexpr int minChunk = 8192;
        while (pending.size() >= minChunk) {
            int take = (pending.size() / 4) * 4;
            submitBlock(pending.left(take));
            pending.remove(0, take);
        }
    }

    void flushRemaining() {
        if (!hWaveOut) return;
        reclaimDone();
        int take = (pending.size() / 4) * 4;
        if (take > 0) {
            submitBlock(pending.left(take));
            pending.remove(0, take);
        }
    }

    void reclaimDone() {
        if (!hWaveOut) return;
        for (int i = blocks.size() - 1; i >= 0; --i) {
            if (blocks[i]->hdr.dwFlags & WHDR_DONE) {
                waveOutUnprepareHeader(hWaveOut, &blocks[i]->hdr, sizeof(WAVEHDR));
                delete blocks[i];
                blocks.removeAt(i);
            }
        }
    }

    void stop() {
        pending.clear();
        if (hWaveOut) {
            waveOutReset(hWaveOut);
            for (AudioBlock *b : blocks) {
                waveOutUnprepareHeader(hWaveOut, &b->hdr, sizeof(WAVEHDR));
                delete b;
            }
            blocks.clear();
            waveOutClose(hWaveOut);
            hWaveOut = nullptr;
        }
    }

private:
    void submitBlock(const QByteArray &pcm) {
        auto *b = new AudioBlock();
        b->data = pcm;
        b->hdr.lpData = b->data.data();
        b->hdr.dwBufferLength = static_cast<DWORD>(b->data.size());
        if (waveOutPrepareHeader(hWaveOut, &b->hdr, sizeof(WAVEHDR)) == MMSYSERR_NOERROR) {
            if (waveOutWrite(hWaveOut, &b->hdr, sizeof(WAVEHDR)) == MMSYSERR_NOERROR) {
                blocks.append(b);
                return;
            }
            waveOutUnprepareHeader(hWaveOut, &b->hdr, sizeof(WAVEHDR));
        }
        delete b;
    }

    HWAVEOUT hWaveOut = nullptr;
    QByteArray pending;
    QList<AudioBlock*> blocks;
};
#else
class WinWaveOutPlayer {
public:
    ~WinWaveOutPlayer() { stop(); }

    bool start(int sampleRate = 44100, int channels = 2) {
        stop();
        proc = new QProcess();
        QString pwCat = QStandardPaths::findExecutable("pw-cat");
        QString paplay = QStandardPaths::findExecutable("paplay");
        QString aplay = QStandardPaths::findExecutable("aplay");

        if (!pwCat.isEmpty()) {
            proc->start(pwCat, {"--playback", "--raw", "--format=s16",
                                "--rate=" + QString::number(sampleRate),
                                "--channels=" + QString::number(channels), "-"});
        } else if (!paplay.isEmpty()) {
            proc->start(paplay, {"--raw", "--format=s16le",
                                 "--rate=" + QString::number(sampleRate),
                                 "--channels=" + QString::number(channels)});
        } else if (!aplay.isEmpty()) {
            proc->start(aplay, {"-q", "-f", "S16_LE",
                                "-r", QString::number(sampleRate),
                                "-c", QString::number(channels), "-"});
        } else {
            delete proc;
            proc = nullptr;
            return false;
        }
        return proc->waitForStarted(1000);
    }

    void feed(const QByteArray &chunk) {
        if (proc && proc->state() == QProcess::Running && !chunk.isEmpty()) {
            proc->write(chunk);
        }
    }

    void flushRemaining() {}
    void reclaimDone() {}

    void stop() {
        if (proc) {
            if (proc->state() != QProcess::NotRunning) {
                proc->closeWriteChannel();
                proc->terminate();
                if (!proc->waitForFinished(300)) proc->kill();
            }
            delete proc;
            proc = nullptr;
        }
    }

private:
    QProcess *proc = nullptr;
};
#endif

class RangeTimelineWidget : public QWidget {
public:
    explicit RangeTimelineWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumHeight(76);
        setCursor(Qt::PointingHandCursor);
    }

    std::function<void(int, int, int)> onRangeChanged;

    void setDuration(int seconds) {
        durationSec = std::max(1, seconds);
        startSec = 0;
        endSec = durationSec;
        playheadSec = 0;
        update();
    }

    void setRange(int s, int e) {
        startSec = std::clamp(s, 0, durationSec);
        endSec = std::clamp(e, startSec, durationSec);
        update();
    }

    void setPlayhead(int sec) {
        playheadSec = std::clamp(sec, 0, durationSec);
        update();
    }

    int getStart() const { return startSec; }
    int getEnd() const { return endSec; }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        bool dark = isEffectiveDarkMode();
        const PastelPalette &pal = getPastelPalettes()[getSavedThemePalette()];

        QColor bgCol     = QColor(dark ? pal.darkInput : pal.lightInput);
        QColor borderCol = QColor(dark ? pal.darkBorder : pal.lightBorder);
        QColor tickCol   = dark ? QColor("#475569") : QColor("#94A3B8");
        QColor trackCol  = QColor(dark ? pal.darkBtn : pal.lightTab);
        QColor textCol   = dark ? QColor("#CBD5E1") : QColor("#334155");
        QColor headCol   = dark ? QColor("#FFFFFF") : QColor("#0F172A");

        int margin = 18;
        int trackW = width() - margin * 2;
        int trackY = 30;
        int trackH = 14;

        p.setPen(QPen(borderCol, 1));
        p.setBrush(bgCol);
        p.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 10, 10);

        p.setPen(tickCol);
        for (int i = 0; i <= 10; ++i) {
            int tx = margin + (trackW * i) / 10;
            p.drawLine(tx, 10, tx, 20);
        }

        p.setPen(Qt::NoPen);
        p.setBrush(trackCol);
        p.drawRoundedRect(margin, trackY, trackW, trackH, 7, 7);

        int sx = margin + (trackW * startSec) / durationSec;
        int ex = margin + (trackW * endSec) / durationSec;
        int px = margin + (trackW * playheadSec) / durationSec;

        QLinearGradient grad(sx, trackY, ex, trackY);
        grad.setColorAt(0, QColor(pal.primary));
        grad.setColorAt(1, QColor(pal.secondary));
        p.setBrush(grad);
        p.drawRoundedRect(sx, trackY, std::max(4, ex - sx), trackH, 7, 7);

        p.setPen(QPen(headCol, 2));
        p.drawLine(px, trackY - 7, px, trackY + trackH + 7);

        p.setPen(QPen(QColor("#FFFFFF"), 2));
        p.setBrush(QColor(pal.primary));
        p.drawEllipse(QPoint(sx, trackY + trackH / 2), 9, 9);
        p.setBrush(QColor(pal.accent));
        p.drawEllipse(QPoint(ex, trackY + trackH / 2), 9, 9);

        p.setPen(textCol);
        QFont f = font();
        f.setPointSize(9);
        f.setBold(true);
        p.setFont(f);
        p.drawText(margin, height() - 8, "IN: " + secToTimecode(startSec));
        p.drawText(width() / 2 - 42, height() - 8, "LEN: " + secToTimecode(endSec - startSec));
        p.drawText(width() - margin - 90, height() - 8, "OUT: " + secToTimecode(endSec));
    }

    void mousePressEvent(QMouseEvent *ev) override {
        int mx = static_cast<int>(ev->position().x());
        int margin = 18;
        int trackW = std::max(1, width() - margin * 2);
        int sx = margin + (trackW * startSec) / durationSec;
        int ex = margin + (trackW * endSec) / durationSec;
        draggingHandle = (std::abs(mx - sx) <= std::abs(mx - ex)) ? 1 : 2;
        updateFromX(mx);
    }

    void mouseMoveEvent(QMouseEvent *ev) override {
        if (draggingHandle != 0) updateFromX(static_cast<int>(ev->position().x()));
    }

    void mouseReleaseEvent(QMouseEvent *) override { draggingHandle = 0; }

private:
    void updateFromX(int mx) {
        int margin = 18;
        int trackW = std::max(1, width() - margin * 2);
        double ratio = std::clamp(double(mx - margin) / trackW, 0.0, 1.0);
        int sec = static_cast<int>(ratio * durationSec);
        if (draggingHandle == 1) startSec = std::min(sec, endSec);
        else if (draggingHandle == 2) endSec = std::max(sec, startSec);
        playheadSec = sec;
        update();
        if (onRangeChanged) onRangeChanged(startSec, endSec, sec);
    }

    int durationSec = 100;
    int startSec = 0;
    int endSec = 100;
    int playheadSec = 0;
    int draggingHandle = 0;
};

class MediaToolsTab : public QWidget {
public:
    explicit MediaToolsTab(QWidget *parent = nullptr) : QWidget(parent) {
        auto *root = new QVBoxLayout(this);
        root->setContentsMargins(20, 16, 20, 16);
        root->setSpacing(10);

        auto *fileRow = new QHBoxLayout();
        fileRow->setSpacing(10);
        inputPathEdit = new QLineEdit(this);
        browseBtn = new QPushButton(this);
        browseBtn->setProperty("accent", true);
        modeCombo = new QComboBox(this);
        modeCombo->addItem("", "trim_video");
        modeCombo->addItem("", "extract_mp3");
        modeCombo->addItem("", "trim_mp3");
        modeCombo->addItem("", "mute_video");
        fileRow->addWidget(inputPathEdit, 2);
        fileRow->addWidget(browseBtn);
        fileRow->addWidget(modeCombo, 1);
        root->addLayout(fileRow);

        // กล่อง Preview รองรับสัดส่วนเปอร์เซ็นต์หน้าจอ (50% / 75% / 100%) และโหมดเต็มจอ
        auto *previewCard = new QFrame(this);
        previewCard->setProperty("card", true);
        auto *prevLay = new QVBoxLayout(previewCard);
        prevLay->setContentsMargins(12, 12, 12, 12);
        prevLay->setSpacing(10);

        previewViewport = new QWidget(previewCard);
        previewViewport->setMinimumHeight(210);
        previewViewport->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        previewViewport->installEventFilter(this);

        previewLabel = new QLabel(previewViewport);
        previewLabel->setProperty("preview", true);
        previewLabel->setAlignment(Qt::AlignCenter);
        previewLabel->setWordWrap(true);
        prevLay->addWidget(previewViewport, 1);

        auto *ctrlRow = new QHBoxLayout();
        ctrlRow->setSpacing(8);
        playRangeBtn = new QPushButton(this);
        playRangeBtn->setProperty("primary", true);
        stopPreviewBtn = new QPushButton(this);
        stopPreviewBtn->setProperty("danger", true);
        stopPreviewBtn->setEnabled(false);

        viewSizeLbl = new QLabel(this);
        viewSizeLbl->setProperty("muted", true);
        viewSizeCombo = new QComboBox(this);
        viewSizeCombo->addItem("50%", 50);
        viewSizeCombo->addItem("75%", 75);
        viewSizeCombo->addItem("100%", 100);
        viewSizeCombo->setCurrentIndex(2); // ค่าเริ่มต้น 100%

        fullscreenBtn = new QPushButton(this);

        curTimeLbl = new QLabel("00:00:00", this);
        curTimeLbl->setProperty("muted", true);

        ctrlRow->addWidget(playRangeBtn);
        ctrlRow->addWidget(stopPreviewBtn);
        ctrlRow->addSpacing(6);
        ctrlRow->addWidget(viewSizeLbl);
        ctrlRow->addWidget(viewSizeCombo);
        ctrlRow->addWidget(fullscreenBtn);
        ctrlRow->addStretch();
        ctrlRow->addWidget(curTimeLbl);
        prevLay->addLayout(ctrlRow);
        root->addWidget(previewCard, 1);

        // การ์ด Timeline
        auto *tlCard = new QFrame(this);
        tlCard->setProperty("card", true);
        auto *tlLay = new QVBoxLayout(tlCard);
        tlLay->setContentsMargins(14, 10, 14, 10);
        tlLay->setSpacing(8);

        timeline = new RangeTimelineWidget(this);
        tlLay->addWidget(timeline);

        auto *timeRow = new QHBoxLayout();
        timeRow->setSpacing(10);
        startLbl = new QLabel(this);
        startTimeEdit = new QLineEdit("00:00:00", this);
        endLbl = new QLabel(this);
        endTimeEdit = new QLineEdit("00:01:00", this);
        timeRow->addWidget(startLbl);
        timeRow->addWidget(startTimeEdit);
        timeRow->addSpacing(12);
        timeRow->addWidget(endLbl);
        timeRow->addWidget(endTimeEdit);
        tlLay->addLayout(timeRow);
        root->addWidget(tlCard);

        // การ์ดเลือก Path ที่เก็บไฟล์ที่ตัดต่อแล้ว
        auto *outCard = new QFrame(this);
        outCard->setProperty("card", true);
        auto *outLay = new QHBoxLayout(outCard);
        outLay->setContentsMargins(14, 10, 14, 10);
        outLay->setSpacing(10);
        outDirLbl = new QLabel(this);
        outDirEdit = new QLineEdit(this);
        browseOutDirBtn = new QPushButton(this);
        outLay->addWidget(outDirLbl);
        outLay->addWidget(outDirEdit, 1);
        outLay->addWidget(browseOutDirBtn);
        root->addWidget(outCard);

        progressBar = new QProgressBar(this);
        progressBar->setRange(0, 100);
        root->addWidget(progressBar);

        auto *btnRow = new QHBoxLayout();
        btnRow->setSpacing(10);
        runBtn = new QPushButton(this);
        runBtn->setProperty("primary", true);
        cancelBtn = new QPushButton(this);
        cancelBtn->setProperty("danger", true);
        cancelBtn->setEnabled(false);
        openFolderBtn = new QPushButton(this);
        toggleLogBtn = new QPushButton(this);
        btnRow->addWidget(runBtn);
        btnRow->addWidget(cancelBtn);
        btnRow->addStretch();
        btnRow->addWidget(openFolderBtn);
        btnRow->addWidget(toggleLogBtn);
        root->addLayout(btnRow);

        logBox = new QTextEdit(this);
        logBox->setReadOnly(true);
        logBox->setMaximumHeight(90);
        logBox->setVisible(false);
        root->addWidget(logBox);

        fsDlg = new FullscreenPreviewDialog(this, true);
        fsDlg->onScaleChanged = [this](int pct) {
            setPreviewPercent(pct, true);
        };

        proc = new QProcess(this);
        previewProc = new QProcess(this);
        streamProc = new QProcess(this);
        audioProc = new QProcess(this);
        previewTimer = new QTimer(this);
        previewTimer->setSingleShot(true);
        previewTimer->setInterval(120);

        playheadTimer = new QTimer(this);
        playheadTimer->setInterval(150);

        loadSettings();
        setLanguage(true);

        QTimer::singleShot(0, this, [this]() {
            applyPreviewPercentSize();
            renderScaledFrame();
        });

        #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
        connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, this, [this](Qt::ColorScheme) {
            timeline->update();
        });
#endif

        connect(viewSizeCombo, &QComboBox::currentIndexChanged, this, [this]() {
            int pct = selectedViewPercent();
            setPreviewPercent(pct, false);
            saveSettings();
        });

        connect(fullscreenBtn, &QPushButton::clicked, this, [this]() {
            fsDlg->setLanguage(isThai);
            fsDlg->setScalePercent(selectedViewPercent());
            fsDlg->setRawFrame(currentRawFrame);
            fsDlg->setStatusText(curTimeLbl->text());
            fsDlg->openFullscreen();
        });

        connect(previewTimer, &QTimer::timeout, this, [this]() { fetchPreviewFrame(pendingPreviewSec); });

        connect(browseOutDirBtn, &QPushButton::clicked, this, [this]() {
            QString d = QFileDialog::getExistingDirectory(
                this, isThai ? "เลือกโฟลเดอร์เก็บไฟล์ที่ตัดต่อแล้ว" : "Select Output Folder", outDirEdit->text());
            if (!d.isEmpty()) {
                outDirEdit->setText(d);
                lastOutputFile.clear();
                saveSettings();
            }
        });

        connect(outDirEdit, &QLineEdit::textChanged, this, [this]() {
            lastOutputFile.clear();
        });

        connect(previewProc, &QProcess::finished, this, [this](int code, QProcess::ExitStatus) {
            if (code == 0 && !isPlayingInApp) {
                QByteArray imgData = previewProc->readAllStandardOutput();
                QPixmap pix;
                if (pix.loadFromData(imgData, "JPG")) {
                    currentRawFrame = pix;
                    renderScaledFrame();
                }
            }
        });

        connect(streamProc, &QProcess::readyReadStandardOutput, this, [this]() {
            if (!isPlayingInApp) return;
            streamBuffer.append(streamProc->readAllStandardOutput());
            while (true) {
                int soi = streamBuffer.indexOf("\xFF\xD8");
                if (soi < 0) {
                    streamBuffer.clear();
                    break;
                }
                if (soi > 0) streamBuffer.remove(0, soi);
                int eoi = streamBuffer.indexOf("\xFF\xD9", 2);
                if (eoi < 0) break;

                QByteArray jpg = streamBuffer.left(eoi + 2);
                streamBuffer.remove(0, eoi + 2);

                QPixmap pix;
                if (pix.loadFromData(jpg, "JPG")) {
                    currentRawFrame = pix;
                    renderScaledFrame();
                }
            }
        });

        connect(audioProc, &QProcess::readyReadStandardOutput, this, [this]() {
            if (!isPlayingInApp) return;
            wavePlayer.feed(audioProc->readAllStandardOutput());
        });

        connect(audioProc, &QProcess::finished, this, [this](int, QProcess::ExitStatus) {
            if (isPlayingInApp) wavePlayer.flushRemaining();
        });

        connect(playheadTimer, &QTimer::timeout, this, [this]() {
            if (!isPlayingInApp) return;
            wavePlayer.reclaimDone();
            int elapsed = static_cast<int>(playClock.elapsed() / 1000);
            int cur = playStartSec + elapsed;
            if (cur > playEndSec) {
                stopInAppPlayback();
                return;
            }
            timeline->setPlayhead(cur);
            QString statusStr = (isThai ? "กำลังเล่น: " : "Playing: ") + secToTimecode(cur) + " / " + secToTimecode(playEndSec);
            curTimeLbl->setText(statusStr);
            if (fsDlg->isVisible()) fsDlg->setStatusText(statusStr);
        });

        connect(playRangeBtn, &QPushButton::clicked, this, [this]() { startInAppPlayback(); });
        connect(stopPreviewBtn, &QPushButton::clicked, this, [this]() { stopInAppPlayback(); });

        timeline->onRangeChanged = [this](int s, int e, int activeSec) {
            stopInAppPlayback();
            startTimeEdit->setText(secToTimecode(s));
            endTimeEdit->setText(secToTimecode(e));
            curTimeLbl->setText("Preview: " + secToTimecode(activeSec));
            pendingPreviewSec = activeSec;
            previewTimer->start();
        };

        connect(startTimeEdit, &QLineEdit::editingFinished, this, [this]() {
            stopInAppPlayback();
            int s = timecodeToSec(startTimeEdit->text());
            timeline->setRange(s, timecodeToSec(endTimeEdit->text()));
            pendingPreviewSec = s;
            previewTimer->start();
        });
        connect(endTimeEdit, &QLineEdit::editingFinished, this, [this]() {
            stopInAppPlayback();
            int e = timecodeToSec(endTimeEdit->text());
            timeline->setRange(timecodeToSec(startTimeEdit->text()), e);
            pendingPreviewSec = e;
            previewTimer->start();
        });

        connect(browseBtn, &QPushButton::clicked, this, [this]() {
            stopInAppPlayback();
            QString f = QFileDialog::getOpenFileName(
                this, isThai ? "เลือกไฟล์วิดีโอหรือเสียง" : "Select Media File", "",
                "Media Files (*.mp4 *.mkv *.webm *.mov *.mp3 *.m4a *.wav);;All Files (*.*)");
            if (!f.isEmpty()) {
                inputPathEdit->setText(f);
                probeDuration(f);
                pendingPreviewSec = 0;
                fetchPreviewFrame(0);
            }
        });

        connect(modeCombo, &QComboBox::currentIndexChanged, this, [this]() {
            QString mode = modeCombo->currentData().toString();
            bool needTime = (mode == "trim_video" || mode == "trim_mp3");
            timeline->setEnabled(needTime);
            startTimeEdit->setEnabled(needTime);
            endTimeEdit->setEnabled(needTime);
        });

        connect(toggleLogBtn, &QPushButton::clicked, this, [this]() { logBox->setVisible(!logBox->isVisible()); });
        connect(runBtn, &QPushButton::clicked, this, [this]() { stopInAppPlayback(); startProcess(); });
        connect(cancelBtn, &QPushButton::clicked, this, [this]() {
            if (proc->state() != QProcess::NotRunning) proc->kill();
        });

        connect(openFolderBtn, &QPushButton::clicked, this, [this]() {
            QString targetDir = outDirEdit->text().trimmed();
            if (!lastOutputFile.isEmpty() && QFileInfo::exists(lastOutputFile)) {
                QString savedDir = QDir::cleanPath(QFileInfo(lastOutputFile).absolutePath());
                if (targetDir.isEmpty() || QDir::cleanPath(targetDir).compare(savedDir, Qt::CaseInsensitive) == 0) {
                    openFolderSafe(this, lastOutputFile, true);
                    return;
                }
            }
            if (!targetDir.isEmpty()) {
                QDir().mkpath(targetDir);
                openFolderSafe(this, targetDir, false);
            } else if (!inputPathEdit->text().trimmed().isEmpty()) {
                openFolderSafe(this, inputPathEdit->text().trimmed(), false);
            } else {
                ModernAlertBridge::information(this, isThai ? "แจ้งเตือน" : "Info",
                    isThai ? "กรุณาเลือกโฟลเดอร์บันทึกไฟล์ก่อนครับ" : "Please select an output folder first.");
            }
        });

        connect(proc, &QProcess::readyReadStandardError, this, [this]() {
            logBox->append(QString::fromUtf8(proc->readAllStandardError()).trimmed());
        });

        connect(proc, &QProcess::finished, this, [this](int exitCode, QProcess::ExitStatus status) {
            progressBar->setRange(0, 100);
            progressBar->setValue(exitCode == 0 ? 100 : 0);
            runBtn->setEnabled(true);
            cancelBtn->setEnabled(false);
            if (status == QProcess::NormalExit && exitCode == 0) {
                ModernAlertBridge::information(this, isThai ? "สำเร็จ" : "Success",
                    (isThai ? "บันทึกไฟล์เรียบร้อย:\n" : "Saved successfully:\n") + lastOutputFile);
            } else {
                logBox->setVisible(true);
                ModernAlertBridge::warning(this, isThai ? "ผิดพลาด" : "Error",
                    isThai ? "ประมวลผลไม่สำเร็จ กรุณาตรวจสอบ Log" : "Processing failed. Check log.");
            }
        });
    }

    ~MediaToolsTab() override {
        stopInAppPlayback();
        if (fsDlg) fsDlg->close();
    }

    void refreshTheme() {
        timeline->update();
        if (fsDlg && fsDlg->isVisible()) {
            applyWindowsTitleBarTheme(fsDlg, isEffectiveDarkMode());
        }
    }

    void setLanguage(bool thai) {
        isThai = thai;
        inputPathEdit->setPlaceholderText(thai ? "เลือกไฟล์วิดีโอหรือเสียงเพื่อพรีวิวและตัดต่อ..." : "Select a video or audio file to preview & edit...");
        browseBtn->setText(thai ? "เลือกไฟล์..." : "Browse...");
        modeCombo->setItemText(0, thai ? "ตัดช่วงวิดีโอ (เร็ว ไม่ลดคุณภาพ)" : "Trim Video (Fast Lossless)");
        modeCombo->setItemText(1, thai ? "แยกเฉพาะเสียง (MP3)" : "Extract Audio (MP3)");
        modeCombo->setItemText(2, thai ? "ตัดช่วง + แยกเฉพาะเสียง (MP3)" : "Trim & Extract Audio (MP3)");
        modeCombo->setItemText(3, thai ? "ลบเสียงออก (Mute MP4)" : "Remove Audio (Mute MP4)");
        if (currentRawFrame.isNull()) {
            previewLabel->setText(thai ? "เลือกไฟล์วิดีโอหรือเสียง แล้วกด '▶ เล่นช่วงที่เลือก' เพื่อเล่นในหน้าต่างนี้" : "Select a media file and press '▶ Play Selection' to preview here");
        }
        playRangeBtn->setText(thai ? "▶ เล่นช่วงที่เลือก" : "▶ Play Selection");
        stopPreviewBtn->setText(thai ? "⏹ หยุด" : "⏹ Stop");
        viewSizeLbl->setText(thai ? "ขนาดพรีวิว:" : "Preview Size:");
        fullscreenBtn->setText(thai ? "⛶ เต็มจอ" : "⛶ Fullscreen");
        startLbl->setText(thai ? "จุดเริ่ม (IN):" : "Start (IN):");
        endLbl->setText(thai ? "จุดจบ (OUT):" : "End (OUT):");
        outDirLbl->setText(thai ? "บันทึกไฟล์ที่:" : "Save Output to:");
        outDirEdit->setPlaceholderText(thai ? "เลือกโฟลเดอร์ที่ต้องการเก็บไฟล์หลังตัดต่อ..." : "Select output folder for exported files...");
        browseOutDirBtn->setText(thai ? "เลือกโฟลเดอร์..." : "Browse...");
        runBtn->setText(thai ? "ส่งออกไฟล์" : "Export Media");
        cancelBtn->setText(thai ? "ยกเลิก" : "Cancel");
        openFolderBtn->setText(thai ? "เปิดโฟลเดอร์" : "Open Folder");
        toggleLogBtn->setText(thai ? "แสดง/ซ่อน Log" : "Toggle Log");
        if (fsDlg) fsDlg->setLanguage(thai);
    }

protected:
    void showEvent(QShowEvent *ev) override {
        QWidget::showEvent(ev);
        QTimer::singleShot(0, this, [this]() {
            applyPreviewPercentSize();
            renderScaledFrame();
        });
    }

    bool eventFilter(QObject *obj, QEvent *ev) override {
        if (obj == previewViewport && (ev->type() == QEvent::Resize || ev->type() == QEvent::Show)) {
            applyPreviewPercentSize();
            renderScaledFrame();
        }
        return QWidget::eventFilter(obj, ev);
    }

    void resizeEvent(QResizeEvent *ev) override {
        QWidget::resizeEvent(ev);
        applyPreviewPercentSize();
        renderScaledFrame();
    }

private:
    int selectedViewPercent() const {
        int v = viewSizeCombo->currentData().toInt();
        return v > 0 ? v : 100;
    }

    void setPreviewPercent(int pct, bool fromFullscreen) {
        if (pct != 50 && pct != 75 && pct != 100) pct = 100;
        for (int i = 0; i < viewSizeCombo->count(); ++i) {
            if (viewSizeCombo->itemData(i).toInt() == pct) {
                if (viewSizeCombo->currentIndex() != i) {
                    viewSizeCombo->blockSignals(true);
                    viewSizeCombo->setCurrentIndex(i);
                    viewSizeCombo->blockSignals(false);
                }
                break;
            }
        }
        applyPreviewPercentSize();
        renderScaledFrame();
        if (!fromFullscreen && fsDlg && fsDlg->isVisible()) {
            fsDlg->setScalePercent(pct);
        }
        saveSettings();
    }

    void applyPreviewPercentSize() {
        if (!previewViewport || !previewLabel) return;
        QSize vpSz = previewViewport->size();
        if (vpSz.width() < 40 || vpSz.height() < 40) return;
        double factor = static_cast<double>(selectedViewPercent()) / 100.0;
        int w = std::max(120, static_cast<int>(vpSz.width() * factor));
        int h = std::max(90, static_cast<int>(vpSz.height() * factor));
        int x = (vpSz.width() - w) / 2;
        int y = (vpSz.height() - h) / 2;
        previewLabel->setGeometry(x, y, w, h);
    }

    void renderScaledFrame() {
        if (currentRawFrame.isNull()) return;
        QSize sz = previewLabel->contentsRect().size();
        if (sz.width() > 10 && sz.height() > 10) {
            previewLabel->setPixmap(currentRawFrame.scaled(sz, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
        if (fsDlg && fsDlg->isVisible()) {
            fsDlg->setRawFrame(currentRawFrame);
        }
    }

    QString findFfmpeg() const {
        QString f = QCoreApplication::applicationDirPath() + "/ffmpeg.exe";
        return QFileInfo::exists(f) ? f : "ffmpeg";
    }

    void startInAppPlayback() {
        QString inFile = inputPathEdit->text().trimmed();
        if (inFile.isEmpty() || !QFileInfo::exists(inFile)) {
            ModernAlertBridge::warning(this, isThai ? "ไม่พบไฟล์" : "File Not Found",
                isThai ? "กรุณาเลือกไฟล์ก่อนกดเล่นครับ" : "Please select a media file first.");
            return;
        }
        stopInAppPlayback();

        playStartSec = timecodeToSec(startTimeEdit->text());
        playEndSec = std::max(playStartSec + 1, timecodeToSec(endTimeEdit->text()));
        int dur = playEndSec - playStartSec;

        isPlayingInApp = true;
        playRangeBtn->setEnabled(false);
        stopPreviewBtn->setEnabled(true);
        streamBuffer.clear();

        if (wavePlayer.start(44100, 2)) {
            QStringList aArgs;
            aArgs << "-re" << "-ss" << secToTimecode(playStartSec)
                  << "-i" << inFile << "-t" << QString::number(dur)
                  << "-vn" << "-f" << "s16le" << "-acodec" << "pcm_s16le"
                  << "-ar" << "44100" << "-ac" << "2" << "pipe:1";
            audioProc->start(findFfmpeg(), aArgs);
        }

        QStringList vArgs;
        vArgs << "-re" << "-ss" << secToTimecode(playStartSec)
              << "-i" << inFile << "-t" << QString::number(dur)
              << "-an" << "-vf" << "scale=-2:min(720\\,ih)"
              << "-r" << "24" << "-q:v" << "4"
              << "-f" << "image2pipe" << "-vcodec" << "mjpeg" << "pipe:1";
        streamProc->start(findFfmpeg(), vArgs);

        if (currentRawFrame.isNull()) {
            previewLabel->setText(isThai ? "🎵 กำลังเล่นเสียงในช่วงที่เลือก..." : "🎵 Playing selected audio range...");
        }

        playClock.restart();
        timeline->setPlayhead(playStartSec);
        playheadTimer->start();
    }

    void stopInAppPlayback() {
        isPlayingInApp = false;
        playheadTimer->stop();
        if (audioProc->state() != QProcess::NotRunning) audioProc->kill();
        if (streamProc->state() != QProcess::NotRunning) streamProc->kill();
        streamBuffer.clear();
        wavePlayer.stop();

        playRangeBtn->setEnabled(true);
        stopPreviewBtn->setEnabled(false);
    }

    void probeDuration(const QString &filePath) {
        QProcess p;
        p.start(findFfmpeg(), QStringList() << "-i" << filePath);
        p.waitForFinished(3000);
        QString err = QString::fromUtf8(p.readAllStandardError());
        static QRegularExpression re(R"(Duration:\s*(\d+):(\d+):(\d+))");
        auto m = re.match(err);
        if (m.hasMatch()) {
            int total = m.captured(1).toInt() * 3600 + m.captured(2).toInt() * 60 + m.captured(3).toInt();
            timeline->setDuration(total);
            startTimeEdit->setText("00:00:00");
            endTimeEdit->setText(secToTimecode(total));
            curTimeLbl->setText("Preview: 00:00:00 / " + secToTimecode(total));
        }
    }

    void fetchPreviewFrame(int sec) {
        QString inFile = inputPathEdit->text().trimmed();
        if (inFile.isEmpty() || !QFileInfo::exists(inFile)) return;
        if (previewProc->state() != QProcess::NotRunning) previewProc->kill();
        QStringList args;
        args << "-ss" << secToTimecode(sec) << "-i" << inFile
             << "-frames:v" << "1" << "-vf" << "scale=-2:min(720\\,ih)" << "-q:v" << "4"
             << "-f" << "image2pipe" << "-vcodec" << "mjpeg" << "pipe:1";
        previewProc->start(findFfmpeg(), args);
    }

    void startProcess() {
        QString inFile = inputPathEdit->text().trimmed();
        if (inFile.isEmpty() || !QFileInfo::exists(inFile)) {
            ModernAlertBridge::warning(this, isThai ? "ไม่พบไฟล์" : "File Not Found",
                isThai ? "กรุณาเลือกไฟล์ต้นฉบับก่อนครับ" : "Please select a source file first.");
            return;
        }
        saveSettings();
        QFileInfo info(inFile);
        QString dir = outDirEdit->text().trimmed();
        if (dir.isEmpty()) dir = info.absolutePath();
        QDir().mkpath(dir);

        QString base = info.completeBaseName();
        QString mode = modeCombo->currentData().toString();
        QString startT = startTimeEdit->text().trimmed();
        QString endT = endTimeEdit->text().trimmed();

        QStringList args;
        args << "-y";
        if (mode == "trim_video") {
            lastOutputFile = dir + "/" + base + "_cut." + info.suffix();
            args << "-ss" << startT << "-to" << endT << "-i" << inFile << "-c" << "copy" << lastOutputFile;
        } else if (mode == "extract_mp3") {
            lastOutputFile = dir + "/" + base + "_audio.mp3";
            args << "-i" << inFile << "-vn" << "-c:a" << "libmp3lame" << "-q:a" << "2" << lastOutputFile;
        } else if (mode == "trim_mp3") {
            lastOutputFile = dir + "/" + base + "_cut_audio.mp3";
            args << "-ss" << startT << "-to" << endT << "-i" << inFile << "-vn" << "-c:a" << "libmp3lame" << "-q:a" << "2" << lastOutputFile;
        } else if (mode == "mute_video") {
            lastOutputFile = dir + "/" + base + "_muted.mp4";
            args << "-i" << inFile << "-an" << "-c:v" << "copy" << lastOutputFile;
        }

        logBox->clear();
        progressBar->setRange(0, 0);
        runBtn->setEnabled(false);
        cancelBtn->setEnabled(true);
        proc->start(findFfmpeg(), args);
    }

    void loadSettings() {
        QSettings st("UniversalMediaDownloader", "MediaStudioSettings");
        QString defDir = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
        outDirEdit->setText(st.value("outDir", defDir).toString());
        setPreviewPercent(100, false);
    }

    void saveSettings() {
        QSettings st("UniversalMediaDownloader", "MediaStudioSettings");
        st.setValue("outDir", outDirEdit->text().trimmed());
        st.setValue("viewPercent", selectedViewPercent());
    }

    bool isThai = true;
    bool isPlayingInApp = false;
    int pendingPreviewSec = 0;
    int playStartSec = 0;
    int playEndSec = 0;
    QPixmap currentRawFrame;
    QByteArray streamBuffer;
    QElapsedTimer playClock;
    WinWaveOutPlayer wavePlayer;

    QWidget *previewViewport;
    FullscreenPreviewDialog *fsDlg;
    QLineEdit *inputPathEdit, *startTimeEdit, *endTimeEdit, *outDirEdit;
    QComboBox *modeCombo, *viewSizeCombo;
    QLabel *previewLabel, *viewSizeLbl, *curTimeLbl, *startLbl, *endLbl, *outDirLbl;
    RangeTimelineWidget *timeline;
    QProgressBar *progressBar;
    QPushButton *browseBtn, *playRangeBtn, *stopPreviewBtn, *fullscreenBtn, *browseOutDirBtn, *runBtn, *cancelBtn, *openFolderBtn, *toggleLogBtn;
    QTextEdit *logBox;
    QProcess *proc, *previewProc, *streamProc, *audioProc;
    QTimer *previewTimer, *playheadTimer;
    QString lastOutputFile;
};
