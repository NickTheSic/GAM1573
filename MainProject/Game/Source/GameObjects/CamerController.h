#pragma once
class CameraController
{
public:
    enum InputFlags
    {
        None = 0,    // 0000 0000
        Up = 1,      // 0000 0001
        Down = 2,    // 0000 0010
        Left = 4,    // 0000 0100
        Right = 8,   // 0000 1000
        Action = 16, // 0001 0000
        Reset = 32,  // 0010 0000
        
        Shift = 128, // 1000 0000
    };

protected:

    unsigned int m_OldFlags;
    unsigned int m_Flags;

public:
    CameraController();
    ~CameraController();

    void SetOldFlags() { m_OldFlags = m_Flags; };

    void OnEvent(fw::Event* pEvent);

    bool WasPressed(InputFlags flag);
    bool IsHeld(InputFlags flag);
    bool WasReleased(InputFlags flag);
};

