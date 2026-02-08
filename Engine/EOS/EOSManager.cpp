#include "EOSManager.h"

#include <QDebug>
#include <QString>

struct SampleConstants
{
    /** The product id for the running application, found on the dev portal */
    static constexpr char ProductId[] = "ec18ece4539a4e1d8839944a1dd5fbfe";
    /** The application id for the running application, found on the dev portal */
    static constexpr char ApplicationId[] = "";
    /** The sandbox id for the running application, found on the dev portal */
    static constexpr char SandboxId[] = "p-ekucy79m29hfgzlrttfquh9jsmje8z";
    /** The deployment id for the running application, found on the dev portal */
    static constexpr char DeploymentId[] = "3083303fcf2a4545bdedb47856d1f637";
    /** Client id of the service permissions entry, found on the dev portal */
    static constexpr char ClientCredentialsId[] = "xyza7891Dnb58VtQNsFryyG8SQ84VT4d";
    /** Client secret for accessing the set of permissions, found on the dev portal */
    static constexpr char ClientCredentialsSecret[] = "gUSCedn8omAmZ/bngIV34kLtFMJXPnEc31b3t1bNTN4";
    /** Game name */
    static constexpr char GameName[] = "Your game name";
    /** Encryption key. Not used by this sample. */
    static constexpr char EncryptionKey[] = "1111111111111111111111111111111111111111111111111111111";
};

EOSManager::EOSManager(QObject* parent)
    : QObject(parent)
{
}

EOSManager::~EOSManager()
{
    shutdown();
}

bool EOSManager::initialize()
{
    /*EOS_InitializeOptions options = {};
    options.ApiVersion = EOS_INITIALIZE_API_LATEST;
    options.ProductName = "MyGame";
    options.ProductVersion = "1.0";

    EOS_EResult result = EOS_Initialize(&options);
    if (result != EOS_EResult::EOS_Success) {
        qWarning() << "Failed to initialize EOS:";// << result;
        return false;
    }

    EOS_Platform_Options platformOptions = {};
    platformOptions.ApiVersion = EOS_PLATFORM_OPTIONS_API_LATEST;
    platformOptions.ProductId = SampleConstants::ProductId;
    platformOptions.SandboxId = SampleConstants::SandboxId;
    platformOptions.DeploymentId = SampleConstants::DeploymentId;
    platformOptions.ClientCredentials.ClientId = SampleConstants::ClientCredentialsId;
    platformOptions.ClientCredentials.ClientSecret = SampleConstants::ClientCredentialsSecret;

    platformHandle = EOS_Platform_Create(&platformOptions);
    if (!platformHandle) {
        qWarning() << "Failed to create EOS platform!";
        return false;
    }

    sessionHandle = EOS_Platform_GetSessionsInterface(platformHandle);
    //matchmakingHandle = EOS_Platform_GetMatchmakingInterface(platformHandle);

    qDebug() << "EOS initialized successfully!";*/
    return true;
}

void EOSManager::shutdown()
{
    /*if (platformHandle) {
        EOS_Platform_Release(platformHandle);
        platformHandle = nullptr;
    }
    EOS_Shutdown();*/
}

void EOSManager::createSession(const QString& sessionName)
{
    /*EOS_Sessions_CreateSessionModificationOptions options = {};
    options.ApiVersion = EOS_SESSIONS_CREATESESSIONMODIFICATION_API_LATEST;
    options.SessionName = sessionName.toUtf8().constData();
    options.MaxPlayers = 4;

    EOS_HSessionModification sessionMod = nullptr;
    EOS_EResult result = EOS_Sessions_CreateSessionModification(sessionHandle, &options, &sessionMod);

    if (result != EOS_EResult::EOS_Success) {
        qWarning() << "Failed to create session modification:";// << result;
        emit sessionCreated(false);
        return;
    }

    EOS_Sessions_UpdateSessionOptions updateOptions = {};
    updateOptions.ApiVersion = EOS_SESSIONS_UPDATESESSION_API_LATEST;
    updateOptions.SessionModificationHandle = sessionMod;

    EOS_Sessions_UpdateSession(sessionHandle, &updateOptions, this, &EOSManager::onCreateSessionCallback);*/
}

/*void EOSManager::onCreateSessionCallback(const EOS_Sessions_UpdateSessionCallbackInfo* Data)
{
    if (Data->ResultCode == EOS_EResult::EOS_Success) {
        qDebug() << "Session created successfully!";
        emit static_cast<EOSManager*>(Data->ClientData)->sessionCreated(true);
    }
    else {
        qWarning() << "Failed to create session!";
        emit static_cast<EOSManager*>(Data->ClientData)->sessionCreated(false);
    }
}*/

/*void EOSManager::findSession()
{
    EOS_Matchmaking_FindSessionsOptions options = {};
    options.ApiVersion = EOS_MATCHMAKING_FINALSESSIONS_API_LATEST;
    options.LocalUserId = nullptr;
    options.MaxSearchResults = 1;

    EOS_Matchmaking_FindSessions(matchmakingHandle, &options, this, &EOSManager::onFindSessionCallback);
}*/

/*void EOSManager::onFindSessionCallback(const EOS_Matchmaking_FindSessionsCallbackInfo* Data)
{
    if (Data->ResultCode == EOS_EResult::EOS_Success && Data->SearchResultsCount > 0) {
        QString sessionId = Data->SearchResults[0].SessionId;
        qDebug() << "Session found: " << sessionId;
        emit static_cast<EOSManager*>(Data->ClientData)->sessionFound(true, sessionId);
    }
    else {
        qWarning() << "No session found.";
        emit static_cast<EOSManager*>(Data->ClientData)->sessionFound(false, "");
    }
}*/
