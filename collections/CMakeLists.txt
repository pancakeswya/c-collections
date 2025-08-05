
add_library(collections STATIC)

target_sources(collections PUBLIC
        rb_tree.h
        rb_tree.c
        darray.h
        darray.c
        ulility.h
        hash_table.h
        hash_table.c
        hash.h
        hash.c
        list.h
        list.c
)

target_include_directories(collections PUBLIC .)