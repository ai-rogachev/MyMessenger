#include "CmdContextClient.h"

#include "commands/CmdMessage.h"
#include "commands/CmdAcceptLogin.h"

CmdContextClient::CmdContextClient()
{
}

CmdContextClient::~CmdContextClient()
{
}

//// void CmdContextClient :: Execute (Command * cmdstd :: unique_ptr <Command> и ответ)
//void CmdContextClient::Execute(Command* cmd)
//{
//}

void CmdContextClient::Execute(CmdAcceptLogin* cmd)
{
	m_viewManager->LoginAccept();
}

void CmdContextClient::Execute(CmdMessage* cmd)
{
	//IClient* client = GetClient();
	//
	//auto msg = std::make_unique<Message>();
	//msg->SetReceiver(m_strClientRecv);
	//msg->SetSender(m_strClientSend);
	//msg->SetMsg(m_strMsg);
	//
	//client->SetMsg(std::move(msg));
	//
	//IViewManager* clientViewManager = GetClientViewManager();
	//if (clientViewManager)
	//{
	//	clientViewManager->ShowMessage(client);
	//	res = true;
	//}
}

void CmdContextClient::Execute(CmdError* cmd)
{
	//IViewManager* clientViewManager = GetClientViewManager();
	//if (clientViewManager == nullptr)
	//	return false;
	//clientViewManager->ShowError(m_errorMsg);
}

void CmdContextClient::SetViewManager(IViewManager* viewManager)
{
}