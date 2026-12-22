-- n_digilfm_10.lua
-- Talk with the skill system staff member in the lobby (Digi-Elf, copy 10): opens the window, shows one page and
-- hands over to the script that continues the conversation.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "スキルシステム・スタッフ")
        mswk10019 = "TALKFONT02/font00/I<429>"
        funcOneMessage(mswk10019)
        be:DMsetLua("bML02074.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
