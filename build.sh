#!/bin/bash

cd c++
make
cd ../go
go build .
cd ..
cp -f c++/l1 ./l1_cpp
cp -f go/l1 ./l1_go
