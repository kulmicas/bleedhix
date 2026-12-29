# syntax=docker/dockerfile:1
ARG VERSION=3.20
FROM alpine:${VERSION} AS build
LABEL maintainer="someone" version="1.0"
ENV PATH="/app/bin:$PATH" MODE=production
WORKDIR /app
COPY --from=base --chown=1000:1000 . /app
RUN apk add --no-cache curl \
    && for f in *.sh; do echo "$f"; done
EXPOSE 8080/tcp
HEALTHCHECK --interval=30s CMD curl -f http://localhost:8080 || exit 1
USER nobody
ENTRYPOINT ["/app/run", "--port", "8080"]
