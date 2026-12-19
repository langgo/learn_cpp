struct Slot<T> {
    value: T,
}
fn main() {
    let count = Slot { value: 6_u32 };
    let flag = Slot { value: false };
    println!("{} {}", count.value, flag.value);
}
