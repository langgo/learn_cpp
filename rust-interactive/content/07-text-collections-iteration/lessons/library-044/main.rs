fn main() {
    let mut values = [10, 20].into_iter();
    println!("first={:?}", values.next());
    println!("second={:?}", values.next());
    println!("end={:?}", values.next());
}
