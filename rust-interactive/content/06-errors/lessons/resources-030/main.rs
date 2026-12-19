use std::panic;
fn main() {
    let mut balance = 10;
    let result = panic::catch_unwind(panic::AssertUnwindSafe(|| {
        balance -= 4;
        panic!("before commit");
    }));
    println!("caught={}; balance={balance}", result.is_err());
}
