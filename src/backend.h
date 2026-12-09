#pragma once

#include <QDir>
#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QTimer>

class Backend : public QObject {
    Q_OBJECT
    Q_PROPERTY(int modelIndex READ modelIndex WRITE setModelIndex NOTIFY modelIndexChanged)
    Q_PROPERTY(int agentIndex READ agentIndex WRITE setAgentIndex NOTIFY agentIndexChanged)
    Q_PROPERTY(bool hermesTerminal READ hermesTerminal WRITE setHermesTerminal NOTIFY hermesTerminalChanged)
    Q_PROPERTY(bool localAiRunning READ localAiRunning NOTIFY localAiRunningChanged)
    Q_PROPERTY(bool launchEnabled READ launchEnabled NOTIFY launchEnabledChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(QStringList detectorCommand READ detectorCommand WRITE setDetectorCommand NOTIFY detectorCommandChanged)
    Q_PROPERTY(QString keyPath READ keyPath WRITE setKeyPath NOTIFY keyPathChanged)
    Q_PROPERTY(int modelCount READ modelCount)

public:
    struct Model {
        QString ompId;
        QString hermesModel;
        QString hermesBaseUrl;
        bool needsKey;
        bool ollama;
        QString label;
    };

    explicit Backend(QObject *parent = nullptr);

    int modelIndex() const;
    void setModelIndex(int index);
    int agentIndex() const;
    void setAgentIndex(int index);
    bool hermesTerminal() const;
    void setHermesTerminal(bool terminal);
    bool localAiRunning() const;
    bool launchEnabled() const;
    QString status() const;
    QStringList detectorCommand() const;
    void setDetectorCommand(const QStringList &command);
    QString keyPath() const;
    void setKeyPath(const QString &path);
    int modelCount() const;
    Q_INVOKABLE QStringList modelLabels() const;

    Q_INVOKABLE void launch();
    Q_INVOKABLE void checkLocalAi();
    Q_INVOKABLE void setWindowActive(bool active);
    Q_INVOKABLE QStringList launchCommand() const;

signals:
    void modelIndexChanged();
    void agentIndexChanged();
    void hermesTerminalChanged();
    void localAiRunningChanged();
    void launchEnabledChanged();
    void statusChanged();
    void detectorCommandChanged();
    void keyPathChanged();

private:
    void updateLaunchState();
    QString gatewayKey() const;

    QList<Model> m_models;
    int m_modelIndex = 0;
    int m_agentIndex = 0;
    bool m_hermesTerminal = true;
    bool m_localAiRunning = false;
    QString m_status;
    QStringList m_detectorCommand = {"pgrep", "-f", "sglang.launch_server"};
    QString m_keyPath = QDir::homePath() + "/.local/state/omarchy/local-ai/gateway.key";
    QTimer m_poll;
};
