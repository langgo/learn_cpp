struct Config {
    host: String,
    port: u16,
    tls: bool,
}
impl Config {
    fn new(host: &str) -> Self {
        Self { host: String::from(host), port: 80, tls: false }
    }
    fn with_port(mut self, port: u16) -> Self {
        self.port = port;
        self
    }
    fn with_tls(mut self) -> Self {
        self.tls = true;
        self
    }
}
fn main() {
    let cfg = Config::new("example.com").with_port(8443).with_tls();
    println!("{}:{} tls={}", cfg.host, cfg.port, cfg.tls);
}
