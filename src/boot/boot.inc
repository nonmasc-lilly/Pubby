struc Partition attr, start_h, start_cs, type, end_h, end_cs, start_lba, length {
    .drive_attributes db attr
    .start_chs        db start_h
                      dw start_cs
    .type             db type
    .end_chs          db end_h
                      dw end_cs
    .start_lba        dd start_lba
    .length           dd length
}
virtual at 0
    PARTITION Partition ?, ?, ?, ?, ?, ?, ?, ?
    sizeof.Partition = $ - PARTITION
end virtual

EXT2_SIGNATURE = 0xEF53

struc ExtSuperblock {
    .inode_number           dd ?
    .block_number           dd ?
    .reserved_blocks        dd ?
    .unallocated_blocks     dd ?
    .unallocated_inodes     dd ?
    .start_block            dd ?
    .block_size             dd ?                ; log2(block size) - 10
    .fragment_size          dd ?                ; log2(fragment size) - 10
    .group_block_number     dd ?
    .group_frag_number      dd ?
    .group_inode_number     dd ?
    .last_mount             dd ?                ; in POSIX time
    .last_written           dd ?                ; in POSIX time
    .since_consistency      dw ?                ; number of times mounted since consistency check
    .before_consistency     dw ?                ; maximum number of times the drive can be mounted before a consistency check
    .signature              dw EXT2_SIGNATURE   ; Ext2 signature
    .file_system_state      dw ?                ; EXT2_FS_STATE_
    .error_method           dw ?                ; EXT2_ERR_
    .version_minor          dw ?
    .last_consistency       dd ?                ; in POSIX time
    .consistency_interval   dd ?                ; in POSIX time, between forced consistency checks
    .OS_ID                  dd ?                ; EXT2_OSID_
    .version_major          dd ?
    .sudo_uid               dw ?                ; user ID which can use reserved blocks
    .sudo_gid               dw ?                ; group ID which can use reserved blocks
; MAJOR >= 1
    .first_unreserved_inode dd ?                ; fixed to 11 in prior versions
    .inode_size             dw ?                ; fixed to 128 in prior versions
    .block_group            dw ?                ; if this is a backup copy, then this is the group it belongs to
    .optional_features      dd ?                ; EXT2_EXT_OPTF_
    .required_features      dd ?                ; EXT2_EXT_REQF_
    .wrreq_features         dd ?                ; EXT2_EXT_RQWF_
    .fsid                   dq ?, ?             ; blkid output
    .volume_name            dq ?, ?             ; Cstring
    .last_mount_path        dq ?, ?, ?, ?       ; Cstring
    .compression_algorithm  dd ?
    .file_prealloc          db ?
    .dir_prealloc           db ?
    .reserved_one           dw ?
    .journal_id             dq ?, ?             ; similar to fsid?
    .journal_inode          dd ?
    .journal_device         dd ?
    .orphan_inodes_head     dd ?
}

virtual at 0
    EXT_SUPERBLOCK ExtSuperblock
    sizeof.ExtSuperblock = 0x400
end virtual

EXT2_ROOT_INODE = 2

EXT2_FS_STATE_CLEAN = 1
EXT2_FS_STATE_ERROR = 2

EXT2_ERR_IGNORE  = 1
EXT2_ERR_REMOUNT = 2 ; mount rdonly
EXT2_ERR_PANIC   = 3

EXT2_OSID_LINUX    = 0
EXT2_OSID_GNU_HURD = 1
EXT2_OSID_MASIX    = 2
EXT2_OSID_FREEBSD  = 3
EXT2_OSID_LITES    = 4

EXT2_EXT_OPTF_DIR_PREALLOCATE   = 0x01
EXT2_EXT_OPTF_AFS_SERVER        = 0x02
EXT2_EXT_OPTF_JOURNAL           = 0x04
EXT2_EXT_OPTF_INODE_ATTR        = 0x08
EXT2_EXT_OPTF_FS_RESIZE         = 0x10
EXT2_EXT_OPTF_DIR_HASH          = 0x20

EXT2_EXT_REQF_COMPRESSION       = 0x01
EXT2_EXT_REQF_DIR_TYPE          = 0x02
EXT2_EXT_REQF_REPLAY_JOURNAL    = 0x04
EXT2_EXT_REQF_JOURNAL_DEVICE    = 0x08

EXT2_EXT_RQWF_SPARSE_SUPERBLOCKS    = 0x01
EXT2_EXT_RQWF_64BIT_FILESIZE        = 0x02
EXT2_EXT_RQWF_DIR_BINARY_TREE       = 0x04

; block numbers start at zero
struc ExtBlockGroupDescriptor {
    .blk_usage_bitmap_bnumber   dd ?
    .inode_usage_bitmap_bnumber dd ?
    .inode_table_bnumber        dd ?
    .unallocated_blocks         dw ?
    .unallocated_inodes         dw ?
    .directory_number           dw ?
}
virtual at 0
    EXT_BLOCK_GROUP_DESCRIPTOR ExtBlockGroupDescriptor
    sizeof.ExtBlockGroupDescriptor = 0x20
end virtual

; inode numbers start at one
struc ExtInode {
    .type_perms         dw ?        ; EXT2_INODE_TYPE_ | EXT2_INODE_PERM_
    .uid                dw ?
    .low_size           dd ?        ; lower 32 bits of inode length
    .last_access        dd ?        ; in POSIX time
    .creation_time      dd ?        ; in POSIX time
    .last_modification  dd ?        ; in POSIX time
    .deletion_time      dd ?        ; in POSIX time
    .gid                dw ?
    .hard_links         dw ?        ; when zero, data may be unallocated
    .data_sectors       dd ?        ; number of sectors in use by the inode
    .flags              dd ?        ; EXT2_INODE_FLAGS_
    .OSv1               dd ?        ; just use as reserved lol
    .direct_bnumber_0   dd ?
    .direct_bnumber_1   dd ?
    .direct_bnumber_2   dd ?
    .direct_bnumber_3   dd ?
    .direct_bnumber_4   dd ?
    .direct_bnumber_5   dd ?
    .direct_bnumber_6   dd ?
    .direct_bnumber_7   dd ?
    .direct_bnumber_8   dd ?
    .direct_bnumber_9   dd ?
    .direct_bnumber_A   dd ?
    .direct_bnumber_B   dd ?
    .single_bnumber     dd ?
    .double_bnumber     dd ?
    .triple_bnumber     dd ?
    .generation         dd ?        ; NFS?
    .ext_attr           dd ?        ; in V >= 1, otherwise reserved
    .ext_upper_size     dd ?        ; upper 32 bits of inode length in V >= 1 or directory ACL if its a directory, otherwise reserved
    .fragment_bnumber   dd ?
    .OSv2               dd ?, ?, ?
}
virtual at 0
    EXT_INODE ExtInode
    sizeof.ExtInode = 0x80
end virtual

EXT2_INODE_TYPE_FIFO            = 0x1000
EXT2_INODE_TYPE_CHAR_DEVICE     = 0x2000
EXT2_INODE_TYPE_DIRECTORY       = 0x4000
EXT2_INODE_TYPE_BLOCK_DEVICE    = 0x6000
EXT2_INODE_TYPE_REGULAR_FILE    = 0x8000
EXT2_INODE_TYPE_SYMBOLIC_LINK   = 0xA000
EXT2_INODE_TYPE_UNIX_SOCKET     = 0xC000

EXT2_INODE_PERM_OTHER_EXEC      = 0x001
EXT2_INODE_PERM_OTHER_WRITE     = 0x002
EXT2_INODE_PERM_OTHER_READ      = 0x004
EXT2_INODE_PERM_GROUP_EXEC      = 0x008
EXT2_INODE_PERM_GROUP_WRITE     = 0x010
EXT2_INODE_PERM_GROUP_READ      = 0x020
EXT2_INODE_PERM_USER_EXEC       = 0x040
EXT2_INODE_PERM_USER_WRITE      = 0x080
EXT2_INODE_PERM_USER_READ       = 0x100
EXT2_INODE_PERM_STICKY          = 0x200
EXT2_INODE_PERM_SET_GID         = 0x400
EXT2_INODE_PERM_SET_UID         = 0x800

EXT2_INODE_FLAGS_SECURE_DELETION                        = 0x00001
EXT2_INODE_FLAGS_KEEP_COPY_UPON_DELETION                = 0x00002
EXT2_INODE_FLAGS_FILE_COMPRESSION                       = 0x00004
EXT2_INODE_FLAGS_SYNCHRONOUS_UPDATES                    = 0x00008
EXT2_INODE_FLAGS_IMMUTABLE_FILE                         = 0x00010
EXT2_INODE_FLAGS_APPEND_ONLY                            = 0x00020
EXT2_INODE_FLAGS_UNINCLUDED_ON_DUMP                     = 0x00040
EXT2_INODE_FLAGS_LAST_ACCESS_TIME_SHOULD_NOT_BE_UPDATED = 0x00080
EXT2_INODE_FLAGS_HASH_INDEXED_DIRECTORY                 = 0x10000
EXT2_INODE_FLAGS_AFS_DIRECTORY                          = 0x20000
EXT2_INODE_FLAGS_JOURNAL_FILE_DATA                      = 0x40000

struc ExtDirectoryEntry {
    .inode      dd ? ; if zero the entry is empty
    .size       dw ? ; complete size of the entry (may be larger than name would imply, next entry is at .inode + *.size)
    .name.len   db ?
    .type       db ? ; only if the feature bit is set EXT2_EXT_DIR_TYPE_
    .name:
}
virtual at 0
    EXT_DIRECTORY_ENTRY ExtDirectoryEntry
end virtual

EXT2_EXT_DIR_TYPE_UNKNOWN       = 0
EXT2_EXT_DIR_TYPE_REGULAR_FILE  = 1
EXT2_EXT_DIR_TYPE_DIRECTORY     = 2
EXT2_EXT_DIR_TYPE_CHAR_DEVICE   = 3
EXT2_EXT_DIR_TYPE_BLOCK_DEVICE  = 4
EXT2_EXT_DIR_TYPE_FIFO          = 5
EXT2_EXT_DIR_TYPE_SOCKET        = 6
EXT2_EXT_DIR_TYPE_SYMBOLIC_LINK = 7

macro strdef name*, [dat] {
common
    label name
    dw @f-$-2
forward
    db dat
common
    @@:
}

macro display_n number, digits {
    local value, pos, digit
    value = number
    pos   = 1 shl ((digits-1) * 4)
    repeat digits
        digit = value / pos
        value = value - (digit * pos)
        pos   = pos shr 4
        if digit < 0xA
            display ('0'+digit)
        else
            display ('7'+digit)
        end if
    end repeat
}
