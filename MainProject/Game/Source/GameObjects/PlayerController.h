#ifndef __PlayerController_H__
#define __PlayerController_H__

class PlayerController
{
public:
    enum InputFlags
    {
        None = 0,
        Up = 1,
        Down = 2,
        Left = 4,
        Right = 8,
        Action = 16,
        Reset = 32,
    };

protected:

    unsigned int m_OldFlags;
    unsigned int m_Flags;

public:
    PlayerController();
    ~PlayerController();

    void SetOldFlags() { m_OldFlags = m_Flags; };

    void OnEvent(fw::Event* pEvent);

    bool WasPressed(InputFlags flag);
    bool IsHeld(InputFlags flag);
    bool WasReleased(InputFlags flag);
};

#endif //__PlayerController_H__
