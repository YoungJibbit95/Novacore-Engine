# NovaCore Networking subsystem sources
target_sources(novacore_engine PRIVATE
    engine/src/net/protocol/BitStream.cpp
    engine/src/net/session/Client.cpp
    engine/src/net/transport/LocalDatagram.cpp
    engine/src/net/transport/Loopback.cpp
    engine/src/net/protocol/Protocol.cpp
    engine/src/net/session/Server.cpp
    engine/src/net/replication/SnapshotReplication.cpp
)
