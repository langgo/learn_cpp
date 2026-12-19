fn main() {
    let present: Option<i32> = Some(8);
    let missing: Option<i32> = None;
    println!("{:?}", present);
    println!("{:?}", missing);

    let count = 253_u8;
    println!("checked={:?} overflow={:?}", count.checked_add(2), count.checked_add(3));
}
