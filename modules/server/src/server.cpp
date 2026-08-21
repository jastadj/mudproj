#include "server.h"

#include <iostream>

#include <sockpp/version.h>

#include "logger.h"
#include "client.h"

void run_echo(sockpp::tcp_socket sock)
{
	ssize_t n;
	char buf[512];

	while ((n = sock.read(buf, sizeof(buf))) > 0)
	{
		std::cout << "socket: " << buf << std::endl;
		sock.write_n(buf, n);
	}

	std::cout << "Connection closed from " << sock.peer_address() << std::endl;
}

Server::Server():
	m_Shutdown(false)
	, m_Port(23)
	, m_TCPAcceptor(nullptr)
	, m_ListenThread(nullptr)
{

}

Server::~Server()
{

}

bool Server::start()
{
	LOG_INFO("sockpp Version: " << getSockppVersion());
	// Init Server
	sockpp::initialize();
	m_TCPAcceptor = new sockpp::tcp_acceptor((in_port_t)m_Port);
	if (!m_TCPAcceptor)
	{
		LOG_ERROR("Error creating the acceptor: " << m_TCPAcceptor->last_error_str());
		return false;
	}
	// Start listening for connections
	m_ListenThread = new std::thread(&Server::listenLoop, this);
	return true;
}

std::string Server::getSockppVersion()
{
	return sockpp::SOCKPP_VERSION;
}

std::vector<Client*> Server::getClients()
{
	std::vector<Client*> clients;
	m_ClientsMutex.lock();
	clients = m_Clients;
	m_ClientsMutex.unlock();
	return clients;
}

void Server::listenLoop()
{
	LOG_INFO("Awaiting connections on port " << m_Port << "...");
	while (!m_Shutdown)
	{
		sockpp::inet_address peer;

		// Accept a new client connection
		sockpp::tcp_socket* sock = new sockpp::tcp_socket(m_TCPAcceptor->accept(&peer));
		LOG_INFO("Received a connection request from " << peer << ", port " << peer.port());

		if (!sock)
		{
			LOG_ERROR("Error accepting incoming connection: " << m_TCPAcceptor->last_error_str());
			delete sock;
		}
		else
		{
			Client* newclient = createClient(sock);
			if (newclient)
			{
				m_ClientsMutex.lock();
				m_Clients.push_back(newclient);
				m_ClientsMutex.unlock();
			}
		}
	}
	LOG_INFO("Exiting server listening loop.");
}

Client* Server::createClient(sockpp::tcp_socket* sock)
{
	Client* newclient = new Client(sock);
	return newclient;
}
