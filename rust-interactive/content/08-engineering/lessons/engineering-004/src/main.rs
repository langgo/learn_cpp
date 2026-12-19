fn main() {
    for value in std::env::args_os().skip(1) { println!("{}", value.to_string_lossy()); }
}
