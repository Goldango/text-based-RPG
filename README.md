# text-based-RPG
An incomplete version of a text-based turn-based roleplaying game. Development started during 2024 and was my first project and served as my way to learn C++ independently while undertaking a project I am motivated by.

Notes:
- Text-based means it runs entirely inside the console. 
- Turn-based is a game term where the friendly and hostile units take turns using their actions to resolve confrontations.
- Only the mobile version for Cxxdroid is available at the moment due to special characters not showing on desktop and certain discrepancies.

Instructions: 
- Letters or words surrounded by << >> indicate the available choices.

Implemented Features:
- Exp system
- Class system
- Simple status' (burn, bleed, paralyzed)
- Stat system
  - Such as strength, health, magic which impacts attacks
- Leveling up
  - Gaining random stats after gaining enough EXP from killing enemies (Is affected by class chosen)
- Item system and equipping
  - At the moment equipping items can only change stats 
- Dynamic turn order depending on unit speed

Unfinished/Unimplemented Features: 
- Gaining skills after leveling up
- Entering other dungeons
- Inventory system
  - Being able to use, drop, equip items
