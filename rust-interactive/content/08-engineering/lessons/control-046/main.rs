static STORE: i32 = 4;
const DEFAULT: i32 = 4;

fn main() {
    let mut local = DEFAULT;
    local += 1;
    println!("static={} const={} local={}", STORE, DEFAULT, local);
}
