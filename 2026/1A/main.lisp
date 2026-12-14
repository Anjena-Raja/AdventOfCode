(defun main ()
	(format t "Enter input file location: ")
	(finish-output)
	(let ((filename (read-line))) 
		(format t "You entered ~a~%" filename)
		(let ((stream (open filename :direction :input)) (line nil))
			(loop 
				do (setf line (read-line stream nil nil))
				while line
				do (format t "~a~%" line))
			(close stream))))

