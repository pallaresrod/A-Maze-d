/*
** EPITECH PROJECT, 2025
** amazed [WSL: Ubuntu-24.04]
** File description:
** main
*/

#include "../../include/amazed.h"
#include "../../include/lib/string.h"

static room_t *find_room(amazed_t *data, char *id)
{
    room_t *temp = data->rooms;

    while (temp != NULL) {
        if (my_strcmp(temp->id, id) == 0)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

static void free_words(char **words)
{
    for (int j = 0; words[j] != NULL; j++)
        free(words[j]);
    free(words);
}

static void append_room(amazed_t *data, room_t *new_room)
{
    room_t *temp = data->rooms;

    if (data->rooms == NULL) {
        data->rooms = new_room;
        return;
    }
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = new_room;
}

static void fill_room(room_t *new_room, char **room_info)
{
    new_room->x = my_str_to_nbr(room_info[1]);
    new_room->y = my_str_to_nbr(room_info[2]);
    new_room->next = NULL;
    new_room->visited = false;
    new_room->back = NULL;
    new_room->links = NULL;
    new_room->robot = 0;
}

static bool is_valid_room(char **info)
{
    return info[0] && info[1] && info[2] && !info[3] && info[0][0] != '\0';
}

static bool create_room(amazed_t *data, int i, bool start, bool end)
{
    room_t *new_room = NULL;
    char **info = str_to_word_arr(data->input[i], ' ');

    if (info == NULL)
        return false;
    if (is_valid_room(info))
        new_room = malloc(sizeof(room_t));
    if (new_room == NULL) {
        free_words(info);
        return false;
    }
    new_room->id = my_strdup(info[0]);
    new_room->start = start;
    new_room->end = end;
    fill_room(new_room, info);
    if (start)
        data->start = new_room;
    if (end)
        data->end = new_room;
    free_words(info);
    append_room(data, new_room);
    return true;
}

static void add_link(room_t *from, room_t *to)
{
    link_t *new_link = malloc(sizeof(link_t));
    link_t *temp = from->links;

    while (temp != NULL) {
        if (temp->room == to)
            return;
        temp = temp->next;
    }
    new_link->room = to;
    new_link->next = from->links;
    from->links = new_link;
}

static void create_link(amazed_t *data, int i)
{
    room_t *room1;
    room_t *room2;
    char **link_info = str_to_word_arr(data->input[i], '-');

    if (link_info == NULL)
        return;
    if (link_info[0] == NULL || link_info[1] == NULL) {
        free_words(link_info);
        return;
    }
    room1 = find_room(data, link_info[0]);
    room2 = find_room(data, link_info[1]);
    if (room1 != NULL && room2 != NULL) {
        add_link(room1, room2);
        add_link(room2, room1);
    }
    free_words(link_info);
}

void handle_start_end(amazed_t *data, int i, bool *is_start,
    bool *is_end)
{
    if (my_strcmp(data->input[i], "##start") == 0)
        *is_start = true;
    if (my_strcmp(data->input[i], "##end") == 0 && *is_start == false)
        *is_end = true;
}

static void strip_comment(char *line)
{
    char *hash = my_strchr(line, '#');
    int len;

    if (hash != NULL)
        *hash = '\0';
    len = my_strlen(line);
    while (len > 0 && (line[len - 1] == ' ' || line[len - 1] == '\t')) {
        len--;
        line[len] = '\0';
    }
}

void handle_linked(amazed_t *data)
{
    bool is_start = false;
    bool is_end = false;

    for (int i = 1; data->input[i] != NULL; i++) {
        if (data->input[i][0] == '#') {
            handle_start_end(data, i, &is_start, &is_end);
            continue;
        }
        if (data->input[i][0] == '\0')
            return;
        strip_comment(data->input[i]);
        if (my_strchr(data->input[i], '-') != NULL) {
            create_link(data, i);
            continue;
        }
        if (!create_room(data, i, is_start, is_end))
            return;
        is_start = false;
        is_end = false;
    }
}
