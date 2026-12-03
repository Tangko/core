#ifndef CUSTOM_LOCALE_H
#define CUSTOM_LOCALE_H

// Script messages are compiled into the server, so they bypass the locales_* tables.
// Pick the text by the client's DB locale: Chinese clients get the zhCN text, everyone
// else gets English. Include this after scriptPCH.h.

inline bool IsZhClient(Player const* player)
{
    return player && player->GetSession() &&
           player->GetSession()->GetSessionDbLocaleIndex() == DB_LOCALE_zhCN;
}

inline char const* LocText(Player const* player, char const* zh, char const* en)
{
    return IsZhClient(player) ? zh : en;
}

#endif