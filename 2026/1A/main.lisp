(defun add_to_table (num table)
	(multiple-value-bind (value present) (gethash num table)
		(if present
			(setf (gethash num table) (+ value 1))
			(setf (gethash num table) 1))))

(defun read_input (table)
	(format t "Enter input file location: ")
	(finish-output)
	(let ((filename (read-line))) 
		(let ((stream (open filename :direction :input)) (line nil))
			(loop 
				do (setf line (read-line stream nil nil))
				while line
				do (add_to_table (parse-integer line) table))
			(close stream))))

(defun main ()
	(let ((table (make-hash-table)))
		(read_input table)))

