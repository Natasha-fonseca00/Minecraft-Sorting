FROM oven/bun:1

WORKDIR /app

COPY package.json bun.lock* ./
RUN bun install

COPY . .

EXPOSE 3000

ENV NODE_ENV=development

CMD ["bun", "x", "next", "dev", "--hostname", "0.0.0.0"]
