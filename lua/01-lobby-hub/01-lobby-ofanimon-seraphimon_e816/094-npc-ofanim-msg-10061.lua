-- n_ofanim_00.lua
-- Talk with Ofanimon in the lobby, started when a player hits (talks to) her; her lines follow the chapter flags. It
-- ends flag 1 (lessons) and sets flag 2 (Death Valley is open); once flags 20 (Leomon is free) and 67 (Apocalymon
-- defeated) are on, it moves on to flag 3 (Death Valley's boss is beaten).

-- Chapter of the lessons: she welcomes the party and introduces herself as leader.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(1) == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10061 = "TALKFONT02/font00/I<430>"
        funcOneMessage(mswk10061)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
        -- The lessons are over; from now on Death Valley is open (flag 2).
        be:FLGset(1, 0)
        be:FLGset(2, 1)
    -- Never reached: the outer condition already asked for flag 1. The same worry about Leomon comes in the next
    -- chapter.
    elseif be:FLGisOn(2) == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10062 = "TALKFONT02/font00/I<431>"
        funcOneMessage(mswk10062)
        mswk10063 = "TALKFONT02/font00/I<432>"
        funcOneMessage(mswk10063)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    else
        -- Developers' warning that the talk has a gap in its conditions; nothing is shown. The same in every branch
        -- below.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    -- Death Valley chapter, Leomon free (20) and Apocalymon defeated (67): the chapter moves on.
    if be:FLGisOn(2) == 1 and be:FLGisOn(20) == 1 and be:FLGisOn(67) == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10064 = "TALKFONT02/font00/I<338>"
        funcOneMessage(mswk10064)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
        be:FLGset(2, 0)
        be:FLGset(3, 1)
        -- Flag 22 is a step of the early story; no script of this stage asks for it.
        be:FLGset(22, 1)
    -- Leomon is free, but Apocalymon is not defeated: she speaks about the Doom Server and the captured Digi-Elves.
    elseif be:FLGisOn(2) == 1 and be:FLGisOn(20) == 1 and be:FLGisOn(67) == 0 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10065 = "TALKFONT02/font00/I<433>"
        funcOneMessage(mswk10065)
        mswk10066 = "TALKFONT02/font00/I<434>"
        funcOneMessage(mswk10066)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    -- Leomon is not free yet: she worries about him and his force in Death Valley.
    elseif be:FLGisOn(2) == 1 and be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10067 = "TALKFONT02/font00/I<431>"
        funcOneMessage(mswk10067)
        mswk10068 = "TALKFONT02/font00/I<432>"
        funcOneMessage(mswk10068)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    -- Never reached: with flag 2 on, one of the three cases above always holds.
    elseif be:FLGisOn(3) == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10069 = "TALKFONT02/font00/I<435>"
        funcOneMessage(mswk10069)
        mswk10070 = "TALKFONT02/font00/I<436>"
        funcOneMessage(mswk10070)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Death Valley's boss is beaten: she cannot protect the server alone and calls for the Protection System.
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10071 = "TALKFONT02/font00/I<437>"
        funcOneMessage(mswk10071)
        mswk10072 = "TALKFONT02/font00/I<438>"
        funcOneMessage(mswk10072)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Dry Land is open and flag 68 (BelialVamdemon defeated) is off: she must stay to protect the server and urges care.
elseif be:FLGisOn(4) == 1 then
    if be:FLGisOn(68) == 0 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10073 = "TALKFONT02/font00/I<439>"
        funcOneMessage(mswk10073)
        mswk10074 = "TALKFONT02/font00/I<440>"
        funcOneMessage(mswk10074)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    -- BelialVamdemon is defeated: she gives thanks, but fears the enemy will strike again.
    elseif be:FLGisOn(68) == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10075 = "TALKFONT02/font00/I<441>"
        funcOneMessage(mswk10075)
        mswk10076 = "TALKFONT02/font00/I<442>"
        funcOneMessage(mswk10076)
        mswk10077 = "TALKFONT02/font00/I<443>"
        funcOneMessage(mswk10077)
        mswk10078 = "TALKFONT02/font00/I<444>"
        funcOneMessage(mswk10078)
        mswk10079 = "TALKFONT02/font00/I<445>"
        funcOneMessage(mswk10079)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
        -- Remembers that she has said this; Seraphimon's talk (n_seraph_00.lua) asks for flag 334.
        be:FLGset(334, 1)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Venom Jungle is open: her energy and Seraphimon's are almost used up, and she asks for help.
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10080 = "TALKFONT02/font00/I<446>"
        funcOneMessage(mswk10080)
        mswk10081 = "TALKFONT02/font00/I<447>"
        funcOneMessage(mswk10081)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Machine Pit is open: she speaks about the last battle, against Mecha Rogue X in the Main Core.
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10082 = "TALKFONT02/font00/I<448>"
        funcOneMessage(mswk10082)
        mswk10083 = "TALKFONT02/font00/I<449>"
        funcOneMessage(mswk10083)
        mswk10084 = "TALKFONT02/font00/I<450>"
        funcOneMessage(mswk10084)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Main story cleared (flag 86): she gives thanks for the peace and asks the party to keep it.
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_ofanim", "オファニモン")
        mswk10085 = "TALKFONT02/font00/I<451>"
        funcOneMessage(mswk10085)
        mswk10086 = "TALKFONT02/font00/I<452>"
        funcOneMessage(mswk10086)
        mswk10087 = "TALKFONT02/font00/I<453>"
        funcOneMessage(mswk10087)
        funcCloseMessage("talk", "n_ofanim", "オファニモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
