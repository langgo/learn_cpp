fn main() {
    let mut slots = [10_i32, 20_i32];
    let mut index = 0_usize;
    println!("before={index}");
    slots[index] += { index = 1; 3_i32 };
    println!("slots={slots:?} index={index}");
}
