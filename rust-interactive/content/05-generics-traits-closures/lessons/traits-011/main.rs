struct Setting<T = u32> {
    value: T,
}
fn main() {
    let defaulted: Setting = Setting { value: 10 };
    let inferred = Setting { value: true };
    println!("{} {}", defaulted.value, inferred.value);
}
