fn duplicate<T: ToOwned + ?Sized>(value: &T) -> T::Owned {
    value.to_owned()
}
fn main() {
    let text: &str = "hello";
    let owned: String = duplicate(text);
    println!("owned={owned} len={}", owned.len());
    let nums: &[i32] = &[1, 2, 3];
    let copied: Vec<i32> = duplicate(nums);
    println!("copied={copied:?}");
    let flag = true;
    let same: bool = duplicate(&flag);
    println!("same={same}");
}
