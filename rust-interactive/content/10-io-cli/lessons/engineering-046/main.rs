mod managed;
use std::ffi::OsString;
use std::process::Command;
fn main() {
    if std::env::args_os().nth(1).as_deref() == Some(std::ffi::OsStr::new("child")) {
        let file = std::env::args_os().nth(2).unwrap();
        println!("unicode={}", file.into_string().is_ok());
        return;
    }
    #[cfg(unix)] {
        use std::os::unix::ffi::OsStringExt;
        let _ = <OsString as OsStringExt>::from_vec(Vec::new());
        let file = OsString::from_vec(vec![0xff]);
        let output = managed::invoke(Command::new(std::env::current_exe().unwrap()).arg("child").arg(file)).unwrap();
        assert!(output.status.success());
        print!("{}", String::from_utf8(output.stdout).unwrap());
    }
}
