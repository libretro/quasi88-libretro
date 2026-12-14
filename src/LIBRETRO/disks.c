#include <file/file_path.h>
#include <streams/file_stream.h>
#include <string/stdstring.h>
#include <vfs/vfs_implementation.h>
#include <compat/msvc.h>

#include "quasi88.h"
#include "drive.h"
#include "event.h"

#include "disks.h"

disk_t retro_disks[MAX_DISK_COUNT];
static drive_swap_t swap;

void disk_display_message(retro_environment_t cb)
{
   if (swap.state == DRIVE_NONE)
      return;
   else
   {
      bool    is_first_drive = swap.state == DRIVE_1;
      char    drive_id       = is_first_drive ? '1' : '2';
      int8_t *index          = is_first_drive ? &swap.index_a : &swap.index_b;
      char    msg[OSD_MAX_FILENAME + 16];
      struct  retro_message rmsg;

      snprintf(msg, sizeof(msg), "Drive %c: %s", drive_id,
            (*index == NO_DISK) ? "No disk" : retro_disks[*index].basename);

      rmsg.frames = MESSAGE_DISPLAY_FRAMES;
      rmsg.msg = msg;
      cb(RETRO_ENVIRONMENT_SET_MESSAGE, &rmsg);
   }
}

void retro_disks_init()
{
   swap.count   = 0;
   swap.index_a = -1;
   swap.index_b = -1;
   swap.state   = DRIVE_NONE;
}

/* The next entry's name buffer, OSD_MAX_FILENAME long, for a name to be
 * written in place; NULL once the list is full. It joins the list only
 * when retro_disks_commit() is called. */
char *retro_disks_slot(void)
{
   return retro_disks_slot_ahead(0);
}

/* The name buffer of the entry that many past the next one, so entries
 * found out of order can be written where they will end up; they join
 * the list, in order, as each is committed. */
char *retro_disks_slot_ahead(unsigned ahead)
{
   if (swap.count + ahead >= MAX_DISK_COUNT)
      return NULL;
   return retro_disks[swap.count + ahead].filename;
}

void retro_disks_commit(void)
{
   disk_t *new_disk = &retro_disks[swap.count];

   new_disk->basename = path_basename(new_disk->filename);
   swap.count++;

   if (swap.count == 1)
      swap.index_a = 0;
   else if (swap.count == 2)
      swap.index_b = 1;
}

bool retro_disks_append(const char *new_filename)
{
   char *slot = retro_disks_slot();

   if (!slot)
      return false;
   strlcpy(slot, new_filename, OSD_MAX_FILENAME);
   retro_disks_commit();
   return true;
}

void retro_disks_start(retro_environment_t cb, bool is_first_drive)
{
   if (is_first_drive)
      swap.state = DRIVE_1;
   else
      swap.state = DRIVE_2;
   disk_display_message(cb);
}

void retro_disks_cycle(retro_environment_t cb, bool right)
{
   if (swap.state == DRIVE_NONE)
      return;
   else
   {
      int8_t  *index = swap.state == DRIVE_1 ? 
          &swap.index_a : &swap.index_b;
      uint8_t  i;

      if (right)
      {
         if (*index < swap.count - 1)
            *index += 1;
      }
      else
      {
         *index -= 1;
         if (*index < 0)
            *index = NO_DISK;
      }
      disk_display_message(cb);
   }
}

void retro_disks_ready()
{
   /* Only the first two go in; the rest wait in the list to be swapped */
   if (swap.count > 0)
      quasi88_disk_insert(DRIVE_1, retro_disks[0].filename, 0, 0);
   if (swap.count > 1)
      quasi88_disk_insert(DRIVE_2, retro_disks[1].filename, 0, 0);
}

void retro_disks_set(retro_environment_t cb)
{
   int8_t  index;
   char    drive_id = swap.state == DRIVE_1 ? '1' : '2';
   char    msg[OSD_MAX_FILENAME];
   struct  retro_message rmsg;

   if (swap.state == DRIVE_1)
      index = swap.index_a;
   else if (swap.state == DRIVE_2)
      index = swap.index_b;
   else
      return;

   if (index != NO_DISK)
   {
      if (!quasi88_disk_insert(swap.state, retro_disks[index].filename, 0, 0))
         snprintf(msg, sizeof(msg), "Drive %c: Error! (%s)", drive_id, retro_disks[index].filename);
      else
         snprintf(msg, sizeof(msg), "Drive %c: %s set.", drive_id, retro_disks[index].basename);
   }
   else
   {
      quasi88_disk_eject(swap.state);
      snprintf(msg, sizeof(msg), "Drive %c: No disk set.", drive_id);
   }
   swap.state = DRIVE_NONE;

   rmsg.frames = MESSAGE_DISPLAY_FRAMES;
   rmsg.msg = msg;
   cb(RETRO_ENVIRONMENT_SET_MESSAGE, &rmsg);
}
