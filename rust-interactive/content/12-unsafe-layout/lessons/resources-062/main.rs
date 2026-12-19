use std::mem::MaybeUninit;
fn main() {
    let mut storage = MaybeUninit::<String>::uninit();
    storage.write(String::from("initialized"));
    // SAFETY: write已完整建立有效String；没有再使用其借用，也只取出一次。
    let owned = unsafe { storage.assume_init() };
    println!("owned={owned}");
}
