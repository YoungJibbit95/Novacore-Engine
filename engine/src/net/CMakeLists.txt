# NovaCore Networking subsystem sources
target_sources(novacore_engine PRIVATE
    engine/src/net/BitStream.cpp
    engine/src/net/Client.cpp
    engine/src/net/LocalDatagram.cpp
    engine/src/net/Loopback.cpp
    engine/src/net/Protocol.cpp
    engine/src/net/Server.cpp
    engine/src/net/SnapshotReplication.cpp
)
