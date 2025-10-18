Test client to make calls to test server, e.g http://127.0.0.1/predict with some json data (in header)
And receive a response (also in json format)

1. install libcurl4-openssl-dev 
`apt-get install libcurl4-openssl-dev`

2. `mkdir build`
`cd build`
`cmake ..`
`cmake --build .`
`./mymodel_client`


