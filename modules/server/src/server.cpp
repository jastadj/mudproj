#include "server.h"

#include <iostream>

#include <sockpp/version.h>

#include "logger.h"
#include "client.h"

Server::Server():
	m_Shutdown(false)
	, m_Port(23)
	, m_TCPAcceptor(nullptr)
	, m_ListenThread(nullptr)
	, m_StartTime(std::chrono::system_clock::now())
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

bool Server::shutdown()
{
	if (!m_Shutdown)
	{
		m_Shutdown = true;
		// Close all clients
		closeAllClients();
		// Stop listening for new connections
		m_TCPAcceptor->close();
		m_ListenThread->join();
		delete m_ListenThread;
		m_ListenThread = nullptr;
		return true;
	}
	return false;
}

std::string Server::getSockppVersion()
{
	return sockpp::SOCKPP_VERSION;
}

std::size_t Server::getUptime_s()
{
	return (std::size_t)((std::chrono::system_clock::now() - m_StartTime).count() * 1e-7);
}

int Server::getClientCount()
{
	int ccount = 0;
	m_ClientsMutex.lock();
	ccount = (int)m_Clients.size();
	m_ClientsMutex.unlock();
	return ccount;
}

std::vector<Client*> Server::getClients()
{
	std::vector<Client*> clients;
	m_ClientsMutex.lock();
	clients = m_Clients;
	m_ClientsMutex.unlock();
	return clients;
}

bool Server::closeClient(int handle)
{
	bool result = false;
	m_ClientsMutex.lock();
	for (int i = 0; i < (int)m_Clients.size(); i++)
	{
		Client* client = m_Clients[i];
		if (client->getID() == handle)
		{
			delete client;
			m_Clients.erase(m_Clients.begin() + i);
			LOG_INFO("Closed client handle " << handle);
			result = true;
			break;
		}
	}
	m_ClientsMutex.unlock();
	if (!result)
	{
		LOG_ERROR("Unable to close client " << handle << ", could not find id.");
	}
	return result;
}

void Server::closeAllClients()
{
	int closed_count = 0;
	std::vector<int> handles;

	LOG_INFO("Closing all clients...");
	m_ClientsMutex.lock();
	for (auto& client : m_Clients)
	{
		handles.push_back(client->getID());
	}
	m_ClientsMutex.unlock();
	
	// Close each handle
	for (auto& handle : handles)
	{
		if (closeClient(handle))
		{
			closed_count++;
		}
	}
	LOG_INFO("Successfully closed " << closed_count << "/" << handles.size() << " clients.");
}

void Server::updateClients()
{
	// Cleanup any disconnected clients
	m_ClientsMutex.lock();
	for (int i = m_Clients.size() - 1; i >= 0; i--)
	{
		Client* client = m_Clients[i];
		if (!client->isOpen())
		{
			delete client;
			m_Clients.erase(m_Clients.begin() + i);
		}
	}
	m_ClientsMutex.unlock();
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
				updateClients();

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
	Client* newclient = new Client(sock, this);
	return newclient;
}
