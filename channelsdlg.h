#ifndef CHANNELSDLG_H
#define CHANNELSDLG_H

#include <QDialog>

class FMSynth;

namespace Ui {
class ChannelsDlg;
}

class ChannelsDlg : public QDialog
{
    Q_OBJECT

public:
     Ui::ChannelsDlg *ui;
    explicit ChannelsDlg(QWidget *parent = 0);
    QString getPatch(int i) const;
    int     getEnabledChannels() const;
    void    applyTo(FMSynth* synt) const;
    ~ChannelsDlg();

};

#endif // CHANNELSDLG_H
