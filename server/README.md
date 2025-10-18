Test server with a model inside it and http API

1. `docker build -t mymodel_image .`
2. Make sure port 5000 is free and run server:
`docker run -p 5000:5000 mymodel_image:latest`
