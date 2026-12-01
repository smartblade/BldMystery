#ifndef BLD_SERVER_INFO_H

#define BLD_SERVER_INFO_H

typedef struct
{
    char name[128];
    int num_players;
    int max_players;
} bld_server_info;

#endif /* BLD_SERVER_INFO_H */
