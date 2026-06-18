#include <QDir>
#include <QComboBox>
#include "channelsdlg.h"
#include "ui_channelsdlg.h"
#include "FM/fm.h"

ChannelsDlg::ChannelsDlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ChannelsDlg)
{
    ui->setupUi(this);
    QDir patches_dir("./patches");
    if (patches_dir.exists()) {
        const QStringList patchFiles = patches_dir.entryList(
            QStringList() << "*.patch", QDir::Files, QDir::Name);
        for (int j = 0; j < 10; ++j) {
            QComboBox* combo = findChild<QComboBox*>("comboBox" + QString::number(j));
            if (!combo)
                continue;
            combo->addItems(patchFiles);
        }
    }

    auto setDefault = [this](int channel, const char* patch) {
        QComboBox* combo = findChild<QComboBox*>("comboBox" + QString::number(channel));
        if (combo && combo->findText(patch) >= 0)
            combo->setCurrentText(patch);
    };
    setDefault(0, "orc.patch");
    setDefault(1, "E.organ.patch");
    setDefault(9, "bell.patch");
}

void ChannelsDlg::applyTo(FMSynth* synt) const
{
    if (!synt)
        return;

    for (int i = 0; i < 10; ++i) {
        const QString patch = getPatch(i);
        if (!patch.isEmpty())
            synt->LoadPatch("./patches/" + patch, i);
    }
    synt->SetEnabledChannels(getEnabledChannels());
}

int ChannelsDlg::getEnabledChannels() const
{
    int word=0;
    word|=(ui->checkBox_1->isChecked() << 0);
    word|=(ui->checkBox_2->isChecked() << 1);
    word|=(ui->checkBox_3->isChecked() << 2);
    word|=(ui->checkBox_4->isChecked() << 3);
    word|=(ui->checkBox_5->isChecked() << 4);
    word|=(ui->checkBox_6->isChecked() << 5);
    word|=(ui->checkBox_7->isChecked() << 6);
    word|=(ui->checkBox_8->isChecked() << 7);
    word|=(ui->checkBox_9->isChecked() << 8);
    word|=(ui->checkBox_10->isChecked() << 9);
    return word;
}

QString ChannelsDlg::getPatch(int i) const
{
    QComboBox* combo = this->findChild<QComboBox*>("comboBox"+QString::number(i));
    return combo->currentText();
}

ChannelsDlg::~ChannelsDlg()
{
    delete ui;
}
