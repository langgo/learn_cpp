use lesson::{Config, inside};

fn main() {
    let _local = inside();
    let base = Config::new("local", 80);
    let Config { host, port, .. } = &base;
    let built = Config::new("remote", 8080);
    println!("outside host={host} port={port} built={} {}", built.host, built.port);
}
