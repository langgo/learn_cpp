#[non_exhaustive]
#[derive(Debug, Clone)]
pub struct Config {
    pub host: String,
    pub port: u16,
}

impl Config {
    pub fn new(host: &str, port: u16) -> Self {
        Self { host: host.to_string(), port }
    }
}

pub fn inside() -> Config {
    let base = Config { host: "local".to_string(), port: 80 };
    let updated = Config { port: 8080, ..base };
    let Config { host, port } = &updated;
    println!("inside host={host} port={port}");
    updated
}
