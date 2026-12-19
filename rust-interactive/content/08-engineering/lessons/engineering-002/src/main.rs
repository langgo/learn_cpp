fn doubled(value: i32) -> i32 { value * 2 }

fn batch<const N: usize>() -> [u8; N] {
    const { assert!(N > 0, "empty batch") };
    [0; N]
}

fn main() {
    println!("{}", doubled(4));
    println!("batch={}", batch::<4>().len());
}
