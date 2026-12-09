#include "backend.h"

#include <QDir>
#include <QFile>
#include <QProcess>

Backend::Backend(QObject *parent) : QObject(parent) {
    m_models = {
        { "ollama/qwen3.8:latest", "qwen3.8", "http://127.0.0.1:11434/v1", false, true, tr("Qwen 3.8 (Ollama)") },
        { "ollama/llama3.1:latest", "llama3.1:latest", "http://127.0.0.1:11434/v1", false, true, tr("Llama 3.1 (Ollama)") },
        { "ollama/gemma4:26b", "gemma4:26b", "http://127.0.0.1:11434/v1", false, true, tr("Gemma 4 26B (Ollama)") },
        { "omarchy-local/Qwen3.8-27B-pi", "bytkim-Qwen3.8-27B-pi-exl3-3.00bpw", "http://127.0.0.1:12434/v1", true, false, tr("Local AI 27B") },
    };
    m_poll.setInterval(5000);
    connect(&m_poll, &QTimer::timeout, this, &Backend::checkLocalAi);
    checkLocalAi();
    updateLaunchState();
}

int Backend::modelIndex() const { return m_modelIndex; }
void Backend::setModelIndex(int index) {
    if (index < 0 || index >= m_models.size() || index == m_modelIndex)
        return;
    m_modelIndex = index;
    emit modelIndexChanged();
    updateLaunchState();
}

int Backend::agentIndex() const { return m_agentIndex; }
void Backend::setAgentIndex(int index) {
    if (index < 0 || index > 1 || index == m_agentIndex)
        return;
    m_agentIndex = index;
    emit agentIndexChanged();
}

bool Backend::hermesTerminal() const { return m_hermesTerminal; }
void Backend::setHermesTerminal(bool terminal) {
    if (terminal == m_hermesTerminal)
        return;
    m_hermesTerminal = terminal;
    emit hermesTerminalChanged();
}

bool Backend::localAiRunning() const { return m_localAiRunning; }

bool Backend::launchEnabled() const {
    return !m_models[m_modelIndex].ollama || !m_localAiRunning;
}

QString Backend::status() const { return m_status; }

QStringList Backend::detectorCommand() const { return m_detectorCommand; }
void Backend::setDetectorCommand(const QStringList &command) {
    if (command == m_detectorCommand)
        return;
    m_detectorCommand = command;
    emit detectorCommandChanged();
    checkLocalAi();
}

QString Backend::keyPath() const { return m_keyPath; }
void Backend::setKeyPath(const QString &path) {
    if (path == m_keyPath)
        return;
    m_keyPath = path;
    emit keyPathChanged();
}

int Backend::modelCount() const { return m_models.size(); }

QStringList Backend::modelLabels() const {
    QStringList labels;
    for (const Model &model : m_models)
        labels << model.label;
    return labels;
}

void Backend::checkLocalAi() {
    QProcess process;
    process.start(m_detectorCommand[0], m_detectorCommand.mid(1));
    process.waitForFinished(2000);
    const bool running = process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
    if (running == m_localAiRunning)
        return;
    m_localAiRunning = running;
    emit localAiRunningChanged();
    updateLaunchState();
}

void Backend::setWindowActive(bool active) {
    if (active) {
        checkLocalAi();
        m_poll.start();
    } else {
        m_poll.stop();
    }
}

void Backend::updateLaunchState() {
    QString status;
    if (m_models[m_modelIndex].ollama && m_localAiRunning)
        status = tr("Local AI is running — stop it to launch Ollama models.");
    emit launchEnabledChanged();
    if (status != m_status) {
        m_status = status;
        emit statusChanged();
    }
}

QString Backend::gatewayKey() const {
    QFile file(m_keyPath);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    return QString::fromUtf8(file.readAll()).trimmed();
}

QStringList Backend::launchCommand() const {
    const Model &model = m_models[m_modelIndex];
    if (m_agentIndex == 0)
        return { "foot", "-e", "omp", "-m", model.ompId };
    if (m_hermesTerminal) {
        QStringList args = { "-e", "hermes", "chat", "-m", model.hermesModel };
        if (model.needsKey) {
            args << "--base-url" << model.hermesBaseUrl;
            if (const QString key = gatewayKey(); !key.isEmpty())
                args << "--api-key" << key;
        }
        args.prepend("foot");
        return args;
    }
    // Desktop: point the gateway's config at the model, restart it when the
    // default changed, and open the app. The key is read here, not baked in.
    QStringList lines = {
        "set -e",
        "cur=$(hermes config get model.default)",
        "if [ \"$cur\" != \"" + model.hermesModel + "\"] ; then",
        "  hermes config set model.default \"" + model.hermesModel + "\"",
        "  hermes config set model.base_url \"" + model.hermesBaseUrl + "\"",
    };
    if (model.needsKey)
        if (const QString key = gatewayKey(); !key.isEmpty())
            lines << "  hermes config set model.api_key \"" + key + "\"";
    lines << "  pkill -f 'hermes_cli.main.*gateway run' || true"
          << "  sleep 2"
          << "  nohup hermes gateway run --quiet --idle-exit --profile default >/dev/null 2>&1 &"
          << "  sleep 2"
          << "fi"
          << "hermes-desktop";
    return { "/bin/sh", "-c", lines.join('\n') };
}

void Backend::launch() {
    if (!launchEnabled())
        return;
    const QStringList command = launchCommand();
    if (!QProcess::startDetached(command.first(), command.mid(1))) {
        m_status = tr("Could not launch %1.").arg(command.first());
        emit statusChanged();
        return;
    }
    const QString what = m_agentIndex == 0 ? tr("omp") : (m_hermesTerminal ? tr("Hermes (terminal)") : tr("Hermes (desktop)"));
    m_status = tr("Launched %1 with %2.").arg(what, m_models[m_modelIndex].label);
    emit statusChanged();
}
