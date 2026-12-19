mod config {
    #[derive(Clone, Copy)]
    pub struct Config { pub retries: u32, secret: u32 }
    impl Config {
        pub fn new() -> Self { Self { retries: 2, secret: 9 } }
        pub fn with_retries(self, retries: u32) -> Self { Self { retries, ..self } }
        pub fn secret(&self) -> u32 { self.secret }
    }
}
fn main() {
    let base = config::Config::new();
    let revised = base.with_retries(5);
    println!("retries={} secret={}", revised.retries, revised.secret());
}
