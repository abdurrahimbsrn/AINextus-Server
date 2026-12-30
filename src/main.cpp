#include "controller/ModelController.hpp"
#include "controller/CorsController.hpp"
#include "controller/SystemController.hpp"
#include "controller/ModelMessagingController.hpp"

#include "AppComponent.hpp"
#include "util/Env.hpp"
#include "oatpp/web/server/interceptor/AllowCorsGlobal.hpp"
#include "oatpp/network/Server.hpp"
#include "oatpp/Environment.hpp"
#include "oatpp/web/server/HttpConnectionHandler.hpp"
#include "oatpp/web/server/HttpRouter.hpp"
#include <csignal>

#include <thread>
#include <chrono>

std::atomic<bool> shouldExit(false);

oatpp::network::Server *globalServer = nullptr; // Pointer'a erişim

void signalHandler(int signum)
{
    if (globalServer)
    {
        OATPP_LOGi("SIGNAL", "Kapanma sinyali alındı.");
        globalServer->stop(); // Bu, server.run() döner
        shouldExit = true;
    }
}
int main()
{

    std::signal(SIGINT, signalHandler); // Kapatma sinyali yakalanacak
    oatpp::Environment::init();
    {
        // Dependency Injection context
        AppComponent components;

        // Router setup
        auto router = oatpp::web::server::HttpRouter::createShared();

        auto corsController = std::make_shared<CorsController>();
        // Register Controller
        auto modelController = std::make_shared<ModelController>();
        auto modelMessagingController = std::make_shared<ModelMessagingController>();
        auto systemController = std::make_shared<SystemController>();

        router->addController(corsController);
        router->addController(modelController);
        router->addController(modelMessagingController);
        router->addController(systemController);

        OATPP_LOGi("Server", "The server has been started. You can access the interface at http://localhost:8300.");

        // Connection handler with CORS - 1.4.0 GÜNCEL KULLANIM
        auto connectionHandler = oatpp::web::server::HttpConnectionHandler::createShared(router);

        // CORS interceptor direkt olarak ekleniyor
        connectionHandler->addResponseInterceptor(
            std::make_shared<oatpp::web::server::interceptor::AllowCorsGlobal>(
                corsOrigin(),                      // origin
                "GET, POST, PUT, DELETE, OPTIONS", // methods
                "Content-Type, Authorization",     // headers
                "86400"                            // max-age
                ));

        // Connection provider
        auto connectionProvider = oatpp::network::tcp::server::ConnectionProvider::createShared(
            {envOr("AINEXTUS_HOST", "127.0.0.1"), 8300, oatpp::network::Address::IP_4});

        oatpp::network::Server server(connectionProvider, connectionHandler);
        globalServer = &server;

        std::thread serverThread([&server]()
                                 {
            server.run();
            OATPP_LOGi("Server", "Server stopped."); });

        // Ana thread sinyal bekliyor
        while (!shouldExit)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        OATPP_LOGi("Main", "The main thread received a shutdown signal, stopping the server...");
        server.stop();
        serverThread.join();
    } // Tüm oatpp objeleri burada scope dışına çıkarak yok edilir
    OATPP_LOGi("Main", "Cleaning environment...");
    oatpp::Environment::destroy();
    return 0;
}
