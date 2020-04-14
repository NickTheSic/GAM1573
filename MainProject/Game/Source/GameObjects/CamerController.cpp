#include "GamePCH.h"
#include "CamerController.h"

using namespace fw;

CameraController::CameraController()
{
    m_Flags = None;
    m_OldFlags = 0;
}

CameraController::~CameraController()
{
}

void CameraController::OnEvent(fw::Event* pEvent)
{
    //unsigned char keys[2][4] = { { 'W', 'S', 'A', 'D' }, { VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT } };

    if (pEvent->GetType() == "InputEvent")
    {
        InputEvent* pIE = (InputEvent*)pEvent;

        if (pIE->GetState() == InputState::Pressed)
        {
            if (pIE->GetKeyCode() == 'I') m_Flags |= Up;
            if (pIE->GetKeyCode() == 'L') m_Flags |= Right;
            if (pIE->GetKeyCode() == 'J') m_Flags |= Left;
            if (pIE->GetKeyCode() == 'K') m_Flags |= Down;
            if (pIE->GetKeyCode() == 'R') m_Flags |= Reset;
            if (pIE->GetKeyCode() == ' ') m_Flags |= Action;
            if (pIE->GetKeyCode() == VK_SHIFT)  m_Flags |= Shift;
        }

        if (pIE->GetState() == InputState::Released)
        {
            if (pIE->GetKeyCode() == 'I') m_Flags &= ~Up;
            if (pIE->GetKeyCode() == 'L') m_Flags &= ~Right;
            if (pIE->GetKeyCode() == 'J') m_Flags &= ~Left;
            if (pIE->GetKeyCode() == 'K') m_Flags &= ~Down;
            if (pIE->GetKeyCode() == 'R') m_Flags &= ~Reset;
            if (pIE->GetKeyCode() == ' ') m_Flags &= ~Action;
            if (pIE->GetKeyCode() == VK_SHIFT)  m_Flags &= ~Shift;
        }
    }
}

bool CameraController::WasPressed(InputFlags flag)
{
    return (m_OldFlags & flag) == 0 && (m_Flags & flag);
}

bool CameraController::IsHeld(InputFlags flag)
{
    return (m_Flags & flag) == flag;
}

bool CameraController::WasReleased(InputFlags flag)
{
    return false;
}

