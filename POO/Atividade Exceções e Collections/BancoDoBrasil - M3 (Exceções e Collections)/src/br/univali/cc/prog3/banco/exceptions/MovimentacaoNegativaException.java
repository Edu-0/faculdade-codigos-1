/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Exception.java to edit this template
 */
package br.univali.cc.prog3.banco.exceptions;

/**
 *
 * @author eduar
 */
public class MovimentacaoNegativaException extends Exception {

    /**
     * Creates a new instance of <code>MovimentacaoNegativaException</code>
     * without detail message.
     */
    public MovimentacaoNegativaException() {
    }

    /**
     * Constructs an instance of <code>MovimentacaoNegativaException</code> with
     * the specified detail message.
     *
     * @param msg the detail message.
     */
    public MovimentacaoNegativaException(String msg) {
        super(msg);
    }
}
