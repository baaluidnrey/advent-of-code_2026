#! /bin/sh
day=$1
shift
runtime_options=$@ # all the remaining arguments after shifting position once

src=main.cpp
target=main

# do everything in the repository of the current day
cd $day

# build
g++ -Wall -std=gnu++23 -c $src
g++ -Wall -std=gnu++23 -o $target $src

# run
./$target $runtime_options

# go back to the root repository
cd ..
