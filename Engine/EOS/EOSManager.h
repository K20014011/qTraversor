#ifndef EOSMANAGER_H
#define EOSMANAGER_H

#include <QObject>

/*#include <eos_sdk.h>
#include <eos_logging.h>
#include <eos_auth.h>
#include <eos_sessions.h>*/

class EOSManager : public QObject {
    Q_OBJECT

public:
    explicit EOSManager(QObject* parent = nullptr);
    ~EOSManager();

    bool initialize();
    void shutdown();

    void createSession(const QString& sessionName);
    //void findSession();

signals:
    //void sessionCreated(bool success);
    //void sessionFound(bool success, const QString& sessionId);

private:
    //EOS_HPlatform platformHandle = nullptr;
    //EOS_HAuth authHandle = nullptr;
    //EOS_HSessions sessionHandle = nullptr;
    //EOS_HMatchmaking matchmakingHandle = nullptr;

    //static void onCreateSessionCallback(const EOS_Sessions_UpdateSessionCallbackInfo* Data);
    //static void onFindSessionCallback(const EOS_Matchmaking_FindSessionsCallbackInfo* Data);
};

#endif // EOSMANAGER_H
