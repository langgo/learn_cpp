use std::collections::HashMap;
use std::sync::LazyLock;

static COUNTS: LazyLock<HashMap<&'static str, i32>> = LazyLock::new(|| {
    println!("initialize");
    HashMap::from([("rust", 3)])
});

fn main() {
    println!("before access");
    let first = LazyLock::force(&COUNTS);
    println!("first={:?}", first.get("rust"));
    let second = LazyLock::force(&COUNTS);
    println!("same_value={}", std::ptr::eq(first, second));
    println!("second={:?}", second.get("rust"));
}
