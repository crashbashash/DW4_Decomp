-- n_agumon_01.lua
-- Talk with the lobby's second Agumon (copy 1), started by hit_n_agumon.lua when a player hits him. He has his own,
-- more warlike lines for each story chapter (flags 1 to 6 and 86); while Death Valley is open they also depend on
-- flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        -- Flag 1, the lessons at the beginning: he speaks of the duty to protect the Digital World's peace.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10945 = "TALKFONT02/font00/I<161>"
        funcOneMessage(mswk10945)
        mswk10946 = "TALKFONT02/font00/I<162>"
        funcOneMessage(mswk10946)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        -- The developers' warning about a gap in the talk's conditions. It shows nothing and is never reached; the
        -- same in each chapter below.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    -- Flag 2, Death Valley is open. Leomon is not free yet: Agumon talks about the search for the Exploration Force.
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10947 = "TALKFONT02/font00/I<163>"
        funcOneMessage(mswk10947)
        mswk10948 = "TALKFONT02/font00/I<164>"
        funcOneMessage(mswk10948)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        -- Leomon is free: he is ready to take on any enemy that comes.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10949 = "TALKFONT02/font00/I<165>"
        funcOneMessage(mswk10949)
        mswk10950 = "TALKFONT02/font00/I<166>"
        funcOneMessage(mswk10950)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        -- Flag 3, Death Valley's boss is beaten: he is eager to fight, then realises that he cannot fight a virus.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10951 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk10951)
        mswk10952 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk10952)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        -- Flag 4, Dry Land is open: he regrets that he could not show his skills, but is glad that all were saved.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10953 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk10953)
        mswk10954 = "TALKFONT02/font00/I<170>"
        funcOneMessage(mswk10954)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        -- Flag 5, Venom Jungle is open: he wonders why the Commanders do not go out and fight.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10955 = "TALKFONT02/font00/I<171>"
        funcOneMessage(mswk10955)
        mswk10956 = "TALKFONT02/font00/I<172>"
        funcOneMessage(mswk10956)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        -- Flag 6, Machine Pit is open: disappointed to be left out, he asks the player to fight for him too.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10957 = "TALKFONT02/font00/I<173>"
        funcOneMessage(mswk10957)
        mswk10958 = "TALKFONT02/font00/I<174>"
        funcOneMessage(mswk10958)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        -- Flag 86, the main story is cleared: he envies the victory over Mecha Rogue X and wants to come along next
        -- time.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10959 = "TALKFONT02/font00/I<175>"
        funcOneMessage(mswk10959)
        mswk10960 = "TALKFONT02/font00/I<176>"
        funcOneMessage(mswk10960)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
