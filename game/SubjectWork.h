#pragma once

/*
SubjectWorkPerPassCheckType::TimeWork::incKillEnemyNum()
SubjectWorkPerPassCheckType::GetCoinWork::incKillEnemyNum()
SubjectWorkPerPassCheckType::AvoidCoinWork::setCoinNumMax(unsigned int)
SubjectWorkPerPassCheckType::Continuous1upWork::add(unsigned int)
SubjectWorkPerPassCheckType::AvoidEnemyWork::incEnemyDamageCount()
SubjectWorkPerPassCheckType::SaveBubbleWork::incBlewBubbleNum()
SubjectWorkPerPassCheckType::SaveBubbleWork::incKillEnemyByBubbleNum()
SubjectWorkPerPassCheckType::KillEnemyWork::incKillEnemyNum()
SubjectWorkPerPassCheckType::RideOnEnemyWork::incRideOnEnemyNum()
*/

class SubjectWorkPerPassCheckType
{
public:
    class TimeWork
    {
        
    };

    class GetCoinWork
    {
        
    };

    class AvoidCoinWork
    {
        
    };

    class Continuous1upWork
    {
    public:
        enum WayOf1up
        {
            //
            cWayOf1up_PlFumi = 1,
            cWayOf1up_PlStar,
            cWayOf1up_AcCombo,
            //
            cWayOf1up_PlCombo = 5
        };
    };

    class AvoidEnemyWork
    {
        
    };

    class SaveBubbleWork
    {
        
    };

    class KillEnemyWork
    {
        
    };

    class RideOnEnemyWork
    {
        
    };
};
