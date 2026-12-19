use std::panic;
fn main() {
    let result = panic::catch_unwind(|| {
        let failed = false;
        if failed { panic!("caught failure"); }
        8
    });
    println!("caught={}", result.is_err());
}
