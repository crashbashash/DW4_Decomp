-- n_digilfm_08.lua
-- Talk of Digi-Elf 8, the treasure maniac with the quest Dungeon of Doom. He offers it only while another quest is in
-- progress (flag 409), and only player 1 can take it, stop it or fetch the reward. After the middle of the quest
-- (flag 389) he runs treasure06.lua and sets flag 420 (quest completion). Once Death Valley's boss is beaten (flag 3)
-- there is no quest any more.

-- Flags 931, 932, 933 say which difficulty is played: normal, hard, very hard. Each has its own block of talks below.
be:FLGset(931, 0)
be:FLGset(932, 0)
be:FLGset(933, 0)
if be:SYSgetDifficulty() == 2 then
    be:FLGset(933, 1)
elseif be:SYSgetDifficulty() == 1 then
    be:FLGset(932, 1)
else
    be:FLGset(931, 1)
end
-- Flag 934: the one who is talking is player 1, whom the texts call the team leader.
be:FLGset(934, 0)
if g_messPlayerNo == 0 then
    be:FLGset(934, 1)
end
-- Normal, quest neither finished (420) nor at its middle (389). Flag 94: this Digi-Elf is in the lobby.
if be:FLGisOn(931) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 0 and be:FLGisOn(389) == 0 and be:FLGisOn(3) == 0 then
    -- No quest in progress: he has no news and asks the player to look in again.
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10563 = "TALKFONT02/font00/I<357>"
        funcOneMessage(mswk10563)
        mswk10564 = "TALKFONT02/font00/I<358>"
        funcOneMessage(mswk10564)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    -- A quest is in progress, but another player than player 1 is talking: he asks for the team leader.
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10565 = "TALKFONT02/font00/I<359>"
        funcOneMessage(mswk10565)
        mswk10566 = "TALKFONT02/font00/I<360>"
        funcOneMessage(mswk10566)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    -- Flag 381 (Dungeon of Doom under way) is off: bML01032.lua offers the quest in place of the present one; yes
    -- runs quest06.lua.
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 1 and be:FLGisOn(381) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10567 = "TALKFONT02/font00/I<361>"
        funcOneMessage(mswk10567)
        mswk10568 = "TALKFONT02/font00/I<362>"
        funcOneMessage(mswk10568)
        mswk10569 = "TALKFONT02/font00/I<363>"
        funcOneMessage(mswk10569)
        be:DMsetLua("bML01032.lua")
        be:DMrun()
    -- Dungeon of Doom is already under way: bML01034.lua asks whether to give it up; yes runs quest06stop.lua.
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 1 and be:FLGisOn(381) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10570 = "TALKFONT02/font00/I<364>"
        funcOneMessage(mswk10570)
        mswk10571 = "TALKFONT02/font00/I<365>"
        funcOneMessage(mswk10571)
        be:DMsetLua("bML01034.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The quest is finished: only praise.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 1 and be:FLGisOn(389) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10572 = "TALKFONT02/font00/I<366>"
        funcOneMessage(mswk10572)
        mswk10573 = "TALKFONT02/font00/I<367>"
        funcOneMessage(mswk10573)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Back from the quest: player 1 goes on to treasure06.lua, which gives a weapon on normal, a new digivolution on hard
-- and very hard.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 0 and be:FLGisOn(389) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10574 = "TALKFONT02/font00/I<368>"
        funcOneMessage(mswk10574)
        be:DMsetLua("treasure06.lua")
        be:DMrun()
        -- Set at once, while the scene still plays; treasure06.lua, which runs later in it, can clear flag 420 again.
        be:FLGset(420, 1)
        -- No script of this stage asks for flag 0. Why it is cleared three times is not known; once would do the
        -- same.
        be:FLGset(0, 0)
        be:FLGset(0, 0)
        be:FLGset(0, 0)
    -- Another player than player 1: he asks for the team leader.
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10575 = "TALKFONT02/font00/I<369>"
        funcOneMessage(mswk10575)
        mswk10576 = "TALKFONT02/font00/I<370>"
        funcOneMessage(mswk10576)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Hard: the same talks again, with the same quest flags.
elseif be:FLGisOn(932) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 0 and be:FLGisOn(389) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10577 = "TALKFONT02/font00/I<357>"
        funcOneMessage(mswk10577)
        mswk10578 = "TALKFONT02/font00/I<358>"
        funcOneMessage(mswk10578)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10579 = "TALKFONT02/font00/I<359>"
        funcOneMessage(mswk10579)
        mswk10580 = "TALKFONT02/font00/I<360>"
        funcOneMessage(mswk10580)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 1 and be:FLGisOn(381) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10581 = "TALKFONT02/font00/I<361>"
        funcOneMessage(mswk10581)
        mswk10582 = "TALKFONT02/font00/I<362>"
        funcOneMessage(mswk10582)
        mswk10583 = "TALKFONT02/font00/I<363>"
        funcOneMessage(mswk10583)
        be:DMsetLua("bML01032.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 1 and be:FLGisOn(381) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10584 = "TALKFONT02/font00/I<364>"
        funcOneMessage(mswk10584)
        mswk10585 = "TALKFONT02/font00/I<365>"
        funcOneMessage(mswk10585)
        be:DMsetLua("bML01034.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 1 and be:FLGisOn(389) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10586 = "TALKFONT02/font00/I<366>"
        funcOneMessage(mswk10586)
        mswk10587 = "TALKFONT02/font00/I<367>"
        funcOneMessage(mswk10587)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 0 and be:FLGisOn(389) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10588 = "TALKFONT02/font00/I<368>"
        funcOneMessage(mswk10588)
        be:DMsetLua("treasure06.lua")
        be:DMrun()
        be:FLGset(420, 1)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10589 = "TALKFONT02/font00/I<369>"
        funcOneMessage(mswk10589)
        mswk10590 = "TALKFONT02/font00/I<370>"
        funcOneMessage(mswk10590)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Very hard: the same talks again.
elseif be:FLGisOn(933) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 0 and be:FLGisOn(389) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10591 = "TALKFONT02/font00/I<357>"
        funcOneMessage(mswk10591)
        mswk10592 = "TALKFONT02/font00/I<358>"
        funcOneMessage(mswk10592)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10593 = "TALKFONT02/font00/I<359>"
        funcOneMessage(mswk10593)
        mswk10594 = "TALKFONT02/font00/I<360>"
        funcOneMessage(mswk10594)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 1 and be:FLGisOn(381) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10595 = "TALKFONT02/font00/I<361>"
        funcOneMessage(mswk10595)
        mswk10596 = "TALKFONT02/font00/I<362>"
        funcOneMessage(mswk10596)
        mswk10597 = "TALKFONT02/font00/I<363>"
        funcOneMessage(mswk10597)
        be:DMsetLua("bML01032.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(934) == 1 and be:FLGisOn(381) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10598 = "TALKFONT02/font00/I<364>"
        funcOneMessage(mswk10598)
        mswk10599 = "TALKFONT02/font00/I<365>"
        funcOneMessage(mswk10599)
        be:DMsetLua("bML01034.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 1 and be:FLGisOn(389) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10600 = "TALKFONT02/font00/I<366>"
        funcOneMessage(mswk10600)
        mswk10601 = "TALKFONT02/font00/I<367>"
        funcOneMessage(mswk10601)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(94) == 1 and be:FLGisOn(420) == 0 and be:FLGisOn(389) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10602 = "TALKFONT02/font00/I<368>"
        funcOneMessage(mswk10602)
        be:DMsetLua("treasure06.lua")
        be:DMrun()
        be:FLGset(420, 1)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10603 = "TALKFONT02/font00/I<369>"
        funcOneMessage(mswk10603)
        mswk10604 = "TALKFONT02/font00/I<370>"
        funcOneMessage(mswk10604)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Any difficulty, Death Valley's boss beaten: he is dismayed that the enemies are back. No quest is offered.
elseif be:FLGisOn(3) == 1 and be:FLGisOn(94) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10605 = "TALKFONT02/font00/I<371>"
        funcOneMessage(mswk10605)
        mswk10606 = "TALKFONT02/font00/I<372>"
        funcOneMessage(mswk10606)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
