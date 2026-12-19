#[derive(Debug, Default)]
enum State {
    #[default]
    Empty,
    Ready(u8),
}

#[derive(Default)]
struct Preferences {
    retries: u32,
    verbose: bool,
}
fn main() {
    let settings = Preferences::default();
    let state = State::default();
    if let State::Ready(code) = State::Ready(1) { assert_eq!(code, 1); }
    println!("retries={}, verbose={}", settings.retries, settings.verbose);
    println!("state={state:?}");
    println!("business_valid={}", settings.retries > 0);
}
